/*
Elegant JavaScript code generation using Babel traverse and Emitter class.
This approach separates code emission from AST traversal and avoids AST pollution.
*/

const generate = require("@babel/generator").default;
const path = require('path');
const { SourceMapGenerator } = require('source-map');
const traverse = require('@babel/traverse').default;

/**
 * Emitter class: Handles code generation without polluting the AST
 * Uses a WeakMap to associate nodes with their emitted code
 */
class Emitter {
  constructor() {
    this.output = [];
    this.nodeCode = new WeakMap();      // Maps AST nodes to generated code
    this.nodeMappings = new WeakMap();  // Maps AST nodes to source mappings
    this.indent = 0;
  }

  /** Store generated code for a node without modifying it */
  setCode(node, code) {
    if (node) this.nodeCode.set(node, code);
  }

  /** Retrieve generated code for a node */
  getCode(node) {
    if (!node) return undefined;
    return this.nodeCode.get(node);
  }

  /** Store source mappings for a node */
  setMappings(node, mappings) {
    if (node) this.nodeMappings.set(node, mappings);
  }

  /** Retrieve source mappings for a node */
  getMappings(node) {
    if (!node) return undefined;
    return this.nodeMappings.get(node);
  }

  /** Count lines in a string */
  countLines(text) {
    if (!text) return 0;
    let count = 0;
    for (const ch of text) if (ch === '\n') count++;
    return count;
  }

  /** Create a source mapping */
  createMapping(node, generatedLine) {
    if (!node || !node.loc) return null;
    return {
      generated: { line: generatedLine, column: 0 },
      original: { line: node.loc.start.line, column: node.loc.start.column },
    };
  }

  /** Shift mappings by line offset */
  shiftMappings(mappings, lineOffset) {
    if (!mappings || lineOffset === 0) return mappings || [];
    return mappings.map(m => ({
      ...m,
      generated: {
        line: m.generated.line + lineOffset,
        column: m.generated.column,
      },
    }));
  }

  /** Get final generated code */
  finalize() {
    return this.output.join('');
  }
}

/**
 * Rewrite array-equality BinaryExpression nodes (flagged by type-check) into
 * CallExpression nodes that call require('dragon2js/lib/support-lib').isDeepStrictEqual.
 * This must run before @babel/generator serialises the AST.
 */
function rewriteArrayEquality(ast) {
  const t = require('@babel/types');
  const root = ast.type === 'File' ? ast : t.file(ast, [], []);

  traverse(root, {
    noScope: true,
    BinaryExpression: {
      exit(path) {
        if (!path.node._arrayEquality) return;

        // Build: require('dragon2js/lib/support-lib').isDeepStrictEqual(left, right)
        // Set extra.raw so @babel/generator emits single quotes to match test expectation.
        const moduleStr = t.stringLiteral('dragon2js/lib/support-lib');
        moduleStr.extra = { rawValue: 'dragon2js/lib/support-lib', raw: "'dragon2js/lib/support-lib'" };
        const requireCall = t.callExpression(t.identifier('require'), [moduleStr]);
        const callee = t.memberExpression(
          requireCall,
          t.identifier('isDeepStrictEqual'),
        );
        let replacement = t.callExpression(callee, [
          path.node.left,
          path.node.right,
        ]);

        // For != comparisons, wrap in a UnaryExpression: !isDeepStrictEqual(...)
        if (path.node._arrayEqualityNegated) {
          replacement = t.unaryExpression('!', replacement);
        }

        path.replaceWith(replacement);
      },
    },
  });

  return ast;
}

/** Main codegen function */
function generateJavaScript(ast, options = {}, source = '', sourceFile = '') {
  if (options.codegen === 'manual') {
    return generateJSManually(ast, source, sourceFile);
  }

  if (options.codegen === 'llvm') {
    const { generateIR } = require('./llvm/main.cjs');
    return generateIR(ast, options, source, sourceFile);
  }
  
  ast = rewriteArrayEquality(ast);
  const result = generate(
    ast,
    {
      sourceMaps: true,
      sourceFileName: sourceFile,
      compact: false,
      retainLines: true
    },
    source
  );

  // Clean source map names (remove $ prefix from Dragon variables)
  if (result.map) {
    result.map = cleanSourceMapNames(result.map);
  }

  return result;
}

/** Custom manual code generation using Emitter */
function generateJSManually(ast, source = '', sourceFile = '') {
  const emitter = new Emitter();

  // @babel/traverse expects a File node as root. The Dragon parser returns a bare Program node, so we wrap it.
  const t = require('@babel/types');
  const root = ast.type === 'File' ? ast : t.file(ast, [], []);

  // Traverse the AST and emit code for each node type
  traverse(root, {
    noScope: true,

    NumericLiteral(path) {
      emitter.setCode(path.node, String(path.node.value));
    },

    BooleanLiteral(path) {
      emitter.setCode(path.node, String(path.node.value));
    },

    StringLiteral(path) {
      emitter.setCode(path.node, JSON.stringify(path.node.value));
    },

    Identifier(path) {
      const name = path.node.name;
      emitter.setCode(path.node, name);
    },

    UnaryExpression: {
      exit(path) {
        const argCode = emitter.getCode(path.node.argument) || '';
        emitter.setCode(path.node, `${path.node.operator}${argCode}`);
        const mappings = emitter.getMappings(path.node.argument) || [];
        emitter.setMappings(path.node, mappings);
      }
    },

    BinaryExpression: {
      exit(path) {
        const leftCode = emitter.getCode(path.node.left) || '';
        const rightCode = emitter.getCode(path.node.right) || '';
        emitter.setCode(path.node, `${leftCode} ${path.node.operator} ${rightCode}`);
        const leftMappings = emitter.getMappings(path.node.left) || [];
        const rightMappings = emitter.getMappings(path.node.right) || [];
        emitter.setMappings(path.node, [...leftMappings, ...rightMappings]);
      }
    },

    LogicalExpression: {
      exit(path) {
        const leftCode = emitter.getCode(path.node.left) || '';
        const rightCode = emitter.getCode(path.node.right) || '';
        emitter.setCode(path.node, `${leftCode} ${path.node.operator} ${rightCode}`);
        const leftMappings = emitter.getMappings(path.node.left) || [];
        const rightMappings = emitter.getMappings(path.node.right) || [];
        emitter.setMappings(path.node, [...leftMappings, ...rightMappings]);
      }
    },

    AssignmentExpression: {
      exit(path) {
        const leftCode = emitter.getCode(path.node.left) || '';
        const rightCode = emitter.getCode(path.node.right) || '';
        emitter.setCode(path.node, `${leftCode} ${path.node.operator} ${rightCode}`);
        const leftMappings = emitter.getMappings(path.node.left) || [];
        const rightMappings = emitter.getMappings(path.node.right) || [];
        emitter.setMappings(path.node, [...leftMappings, ...rightMappings]);
      }
    },

    ExpressionStatement: {
      exit(path) {
        const exprCode = emitter.getCode(path.node.expression) || '';
        const code = `${exprCode};\n`;
        emitter.setCode(path.node, code);
        const currentLine = 1;
        const mapping = emitter.createMapping(path.node, currentLine);
        const childMappings = emitter.getMappings(path.node.expression) || [];
        emitter.setMappings(path.node, mapping ? [mapping, ...childMappings] : childMappings);
      }
    },

    MemberExpression: {
      exit(path) {
        const objCode = emitter.getCode(path.node.object) || '';
        const propCode = emitter.getCode(path.node.property) || '';
        if (path.node.computed) {
          emitter.setCode(path.node, `${objCode}[${propCode}]`);
        } else {
          emitter.setCode(path.node, `${objCode}.${propCode}`);
        }
        const objMappings = emitter.getMappings(path.node.object) || [];
        const propMappings = emitter.getMappings(path.node.property) || [];
        emitter.setMappings(path.node, [...objMappings, ...propMappings]);
      }
    },

    VariableDeclarator: {
      exit(path) {
        const idCode = emitter.getCode(path.node.id) || '';
        const initCode = path.node.init ? (emitter.getCode(path.node.init) || 'undefined') : 'undefined';
        emitter.setCode(path.node, `${idCode} = ${initCode}`);
      }
    },

    VariableDeclaration: {
      exit(path) {
        const declarators = path.node.declarations
          .map(d => emitter.getCode(d) || '')
          .join(', ');
        const code = `let ${declarators};\n`;
        emitter.setCode(path.node, code);
        const mapping = emitter.createMapping(path.node, 1);
        emitter.setMappings(path.node, mapping ? [mapping] : []);
      }
    },

    IfStatement: {
      exit(path) {
        const testCode = emitter.getCode(path.node.test) || '';
        const consequentCode = emitter.getCode(path.node.consequent) || '';
        let code = `if (${testCode}) ${consequentCode}`;
        if (path.node.alternate) {
          const altCode = emitter.getCode(path.node.alternate) || '';
          code += ` else ${altCode}`;
        }
        emitter.setCode(path.node, code);
        const mapping = emitter.createMapping(path.node, 1);
        const childMappings = [
          ...(emitter.getMappings(path.node.consequent) || []),
          ...(path.node.alternate ? (emitter.getMappings(path.node.alternate) || []) : []),
        ];
        emitter.setMappings(path.node, mapping ? [mapping, ...childMappings] : childMappings);
      }
    },

    WhileStatement: {
      exit(path) {
        const testCode = emitter.getCode(path.node.test) || '';
        const bodyCode = emitter.getCode(path.node.body) || '';
        emitter.setCode(path.node, `while (${testCode}) ${bodyCode}`);
        const mapping = emitter.createMapping(path.node, 1);
        const bodyMappings = emitter.getMappings(path.node.body) || [];
        emitter.setMappings(path.node, mapping ? [mapping, ...bodyMappings] : bodyMappings);
      }
    },

    DoWhileStatement: {
      exit(path) {
        const bodyCode = emitter.getCode(path.node.body) || '';
        const testCode = emitter.getCode(path.node.test) || '';
        emitter.setCode(path.node, `do ${bodyCode} while (${testCode});\n`);
        const mapping = emitter.createMapping(path.node, 1);
        const bodyMappings = emitter.getMappings(path.node.body) || [];
        emitter.setMappings(path.node, mapping ? [mapping, ...bodyMappings] : bodyMappings);
      }
    },

    BreakStatement: {
      exit(path) {
        emitter.setCode(path.node, 'break;\n');
        const mapping = emitter.createMapping(path.node, 1);
        emitter.setMappings(path.node, mapping ? [mapping] : []);
      }
    },

    CallExpression: {
      exit(path) {
        const calleeCode = emitter.getCode(path.node.callee) || '';
        const argsCode = path.node.arguments
          .map(a => emitter.getCode(a) || '')
          .join(', ');
        emitter.setCode(path.node, `${calleeCode}(${argsCode})`);
        const calleeMappings = emitter.getMappings(path.node.callee) || [];
        emitter.setMappings(path.node, calleeMappings);
      }
    },

    // IMPORTANT: Handle empty statements (just a semicolon)
    EmptyStatement(path) {
      emitter.setCode(path.node, ';\n');
    },

    BlockStatement: {
      exit(path) {
        let body = '';
        let currentLine = 2;
        const allMappings = [];

        for (const stmt of path.node.body) {
          const stmtCode = emitter.getCode(stmt) || '';
          // Skip if no code generated (shouldn't happen)
          if (stmtCode === '') continue;
          
          const stmtMappings = emitter.getMappings(stmt) || [];
          const shifted = emitter.shiftMappings(stmtMappings, currentLine - 1);
          allMappings.push(...shifted);
          body += stmtCode;
          currentLine += emitter.countLines(stmtCode);
        }

        const code = `{\n${body}}\n`;
        emitter.setCode(path.node, code);
        emitter.setMappings(path.node, allMappings);
      }
    },

    Program: {
      exit(path) {
        let body = '';
        let currentLine = 1;
        const allMappings = [];

        for (const stmt of path.node.body) {
          const stmtCode = emitter.getCode(stmt) || '';
          if (stmtCode === '') continue;
          
          const stmtMappings = emitter.getMappings(stmt) || [];
          const shifted = emitter.shiftMappings(stmtMappings, currentLine - 1);
          allMappings.push(...shifted);
          body += stmtCode;
          currentLine += emitter.countLines(stmtCode);
        }

        emitter.setCode(path.node, body);
        emitter.setMappings(path.node, allMappings);
      }
    },
  });

  // Extract final code and mappings from the Program node
  const programNode = ast.type === 'File' ? ast.program : ast;
  const code = emitter.getCode(programNode) || '';
  const mappings = emitter.getMappings(programNode) || [];

  return {
    code,
    map: buildSourceMap(code, source, sourceFile, mappings),
  };
}

/**  Build a source map from mappings */
function buildSourceMap(code, source, sourceFile, mappings) {
  if (!sourceFile) return null;

  const map = new SourceMapGenerator({ file: sourceFile + '.js' });
  
  // Add the original source file and its content
  map.setSourceContent(sourceFile, source);
  
  // Add all mappings collected during traversal
  for (const m of mappings) {
    if (
      m &&
      m.generated && m.generated.line != null && m.generated.column != null &&
      m.original && m.original.line != null && m.original.column != null
    ) {
      map.addMapping({
        generated: { line: m.generated.line, column: m.generated.column },
        source: sourceFile,
        original: { line: m.original.line, column: m.original.column },
      });
    }
  }
  
  const sourceMap = map.toJSON();
  return cleanSourceMapNames(sourceMap);
}

/** Remove $ prefix from Dragon variable names in source maps */
function cleanSourceMapNames(sourceMap) {
  if (!sourceMap || !Array.isArray(sourceMap.names)) return sourceMap;
  return {
    ...sourceMap,
    names: sourceMap.names.map(name =>
      typeof name === 'string' && name.startsWith('$') ? name.slice(1) : name
    ),
  };
}

module.exports = generateJavaScript;
