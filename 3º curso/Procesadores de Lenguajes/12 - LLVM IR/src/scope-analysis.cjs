/**
 * Scope Analysis Module
 *
 * Performs semantic analysis on the AST to:
 * 1. Build symbol tables for each block
 * 2. Resolve variable declarations and uses
 * 3. Validate scope constraints:
 *    - No undeclared variables
 *    - No redeclarations in the same block
 *    - Break statements only inside loops
 */

const traverse = require('@babel/traverse').default;
const { extractTypeInfo: extractTypeFromNode } = require('./ast-builders.cjs');

/**
 * Represents a symbol (variable) in a scope.
 * Properties:
 *   - name: variable identifier
 *   - type: {baseType, dimensions}
 *   - declaredAt: source location {line, column}
 *   - block: the BlockStatement where declared
 */
class SymbolEntry {
  constructor(name, type, sourceLocation, block) {
    this.name = name;
    this.type = type;       // {baseType: 'int'|'float'|'bool'|'char', dimensions: []}
    this.declaredAt = sourceLocation;
    this.block = block;     // Reference to the AST BlockStatement node where this symbol was declared
  }
}

/**
 * Represents a scope (symbol table) for a block.
 * Properties:
 *   - block: the BlockStatement node
 *   - parent: parent Scope (null for global)
 *   - symbols: Map<name, SymbolEntry>
 */
class Scope {
  constructor(block, parent = null) {
    this.block = block;        // Reference to the AST BlockStatement node that this scope corresponds to
    this.parent = parent;      // Parent scope (null for global)
    this.symbols = new Map();  // Map of variable name to SymbolEntry for variables declared in this block
  }

  /**
   * Look up a symbol in this scope or parent scopes.
   * Returns the SymbolEntry or null if not found.
   */
  lookup(name) {
    if (this.symbols.has(name)) return this.symbols.get(name);
    if (this.parent) return this.parent.lookup(name);
    return null;
  }

  /**
   * Define a symbol in this scope only.
   * Returns true if successful, false if already exists in this scope.
   */
  define(name, entry) {
    if (this.symbols.has(name)) return false;
    this.symbols.set(name, entry);
    return true;
  }

  /** Get all symbols defined in this scope (not parents). */
  getLocalSymbols() {
    return Array.from(this.symbols.values());
  }
}

/** Scope analysis visitor - performs AST traversal and semantic analysis. */
class ScopeAnalysis {
  constructor(ast, options = {}) {
    this.ast = ast;
    this.options = options;
    this.globalScope = null;
    this.currentScope = null;
    this.loopStack = [];  // Stack of currently active loop nodes
    this.errors = [];
  }

  analyze(ast) {
    const self = this;  // So we can use 'this' inside the visitor
    traverse({type: "File", program: ast}, {
      noScope: true,

      Program: {
        enter(path) {
          self._enterBlock(path.node);
        },
        exit() {
          self._exitBlock(); 
        }
      },

      BlockStatement: {
        enter(path) {
          if (path.parent.type === 'Program') path.node._drgScope = self.currentScope;
          else self._enterBlock(path.node);
        },
        exit(path) {
          if (path.parent.type !== 'Program') self._exitBlock();
        }
      },

      VariableDeclaration: {
        enter(path) {
          const id = path.node.declarations[0].id;
          const name = id.name.slice(1);
          const typeInfo = extractTypeFromNode(path.node.typeNode);
          const type = {baseType: typeInfo.basicType.baseType, dimensions: typeInfo.dimensions};
          const sourceLocation = id.loc.start;
          const entry = new SymbolEntry(name, type, sourceLocation, self.currentScope.block);
          const succeful = self.currentScope.define(name, entry);
          if (!succeful) {
            self._addError(
              'RedeclarationError',
              `Variable '${name}' is already declared in this scope`,
              sourceLocation,
              name
            );
          } else {
            // Also attach the entry to the declarator id so codegen can store the address via _symbolEntry
            id._symbolEntry = entry;
          }
        }
      },

      Identifier: {
        enter(path) {
          let name = path.node.name;
          if (!name.startsWith('$')) return;
          if(path.parent.type === 'VariableDeclarator' && path.key === 'id') return;
          name = name.slice(1);
          const entry = self.currentScope.lookup(name);
          if (!entry) {
            self._addError(
              'ScopeError',
              `Variable '${name}' is not declared`,
              path.node.loc.start,
              name
            );
          } else {
            path.node._drgScope = self.currentScope;
            path.node._symbolEntry = entry;
          }
        }
      },

      WhileStatement: {
        enter(path) {
          self._enterLoop(path.node);
        },
        exit() {
          self._exitLoop();
        }
      },

      DoWhileStatement: {
        enter(path) {
          self._enterLoop(path.node);
        },
        exit() {
          self._exitLoop();
        }
      },

      BreakStatement: {
        enter(path) {
          if (self.loopStack.length === 0) {
            self._addError(
              'BreakError',
              'Break statement must be inside a loop',
              path.node.loc.start,
            );
          } else {
            path.node._loopNode = self.loopStack.at(-1);
          }
        }
      }
    });
  }

  _enterBlock(node) {
    this.currentScope = new Scope(node, this.currentScope);
    if (!this.globalScope) this.globalScope = this.currentScope;
    node._drgScope = this.currentScope;
  }

  _exitBlock() {
    this.currentScope = this.currentScope.parent;
  }

  _enterLoop(node) {
    this.loopStack.push(node);
  }

  _exitLoop() {
    this.loopStack.pop();
  }

  _addError(type, message, location, name = null) {
    this.errors.push({type, message, location, name});
  }
}

function scopeAnalyze(ast, options = {}) {
  const analyzer = new ScopeAnalysis(ast, options);
  analyzer.analyze(ast);
  // Attach errors to the AST so the CLI can read them
  ast._scopeErrors = analyzer.errors;
  return ast;
}

module.exports = {
  Scope,
  SymbolEntry,
  ScopeAnalysis,
  scopeAnalyze,
};
