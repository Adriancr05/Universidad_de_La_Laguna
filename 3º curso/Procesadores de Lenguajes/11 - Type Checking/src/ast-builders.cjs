// ─── Location helpers ─── \\

function toLoc(jisonLoc) {
  if (!jisonLoc) return undefined;
  return {
    start: { line: jisonLoc.first_line, column: jisonLoc.first_column },
    end:   { line: jisonLoc.last_line,  column: jisonLoc.last_column  }
  };
}

function withLoc(node, jisonLoc) {
  if (!node || !jisonLoc) return node;
  node.loc = toLoc(jisonLoc);
  return node;
}

// ─── Program / Block ─── \\

function buildProgram(body, loc) {
  return withLoc({
    type: 'Program',
    sourceType: 'script',
    body: body
  }, loc);
}

function buildBlock(body, loc) {
  return withLoc({
    type: 'BlockStatement',
    body: body
  }, loc);
}

// ─── Types ─── \\

function buildType(typeNode, loc) {
  return withLoc(
    typeNode,
    loc
  );
}

// Builder function for basic types
function buildBasicType(basicTypeName) {
  switch (basicTypeName) {
    case 'int':
    case ' float': return {
      kind: 'number',
      baseType: basicTypeName
    };
    case 'bool': return {
      kind: 'boolean',
      baseType: 'bool'
    };
    case 'char': return {
      kind: 'string',
      baseType: 'char'
    };
    default: return {
      kind: 'unknown',
      baseType: 'unknown'
    };
  }
}

function buildArrayType(elementType, size, loc) {
  return withLoc({
    kind: 'array',
    elementType: elementType,
    size: size
  }, loc);
}

// ─── Declarations ─── \\

// Builder function for variable declarations
function buildDecl(typeNode, name, loc) {
  const typeInfo = extractTypeInfo(typeNode);
  const id = buildIdentifier(name, loc);
  const init = generateArrayInit(typeInfo.dimensions, typeInfo.basicType);
  
  return withLoc({
    type: 'VariableDeclaration',
    kind: 'let',
    typeNode: typeNode,
    declarations: [withLoc({
      type: 'VariableDeclarator',
      id: id,
      init: init
    }, loc)]
  }, loc);
}

// ─── Identifiers ─── \\

function buildIdentifier(name, loc) {
  return withLoc({
    type: 'Identifier',
    name: '$' + name
  }, loc);
}

// Helper function for system-generated identifiers (not prefixed)
function buildSystemIdentifier(name, loc) {
  return withLoc({
    type: 'Identifier',
    name: name
  }, loc);
}

// ─── Member expressions (array access) ─── \\

function buildMemberExpression(object, property, loc) {
  return withLoc({
    type: 'MemberExpression',
    object: object,
    property: property,
    computed: true,
    optional: null
  }, loc);
}

// ─── Expressions ─── \\

function buildBinary(operator, left, right, loc) {
  const type = (operator === '||' || operator === '&&')
    ? 'LogicalExpression'
    : 'BinaryExpression';
  return withLoc({
    type: type,
    operator: operator,
    left: left,
    right: right
  }, loc);
}

function buildUnary(operator, argument, loc) {
  if (operator === '-' && argument.type === 'NumericLiteral') {
    return buildNumericLiteral(-argument.value, loc);
  }
  return withLoc({
    type: 'UnaryExpression',
    operator: operator,
    argument: argument,
    prefix: true
  }, loc);
}

function buildNumericLiteral(value, loc) {
  return withLoc({
    type: 'NumericLiteral',
    value: value
  }, loc);
}

function buildBooleanLiteral(value, loc) {
  return withLoc({
    type: 'BooleanLiteral',
    value: value
  }, loc);
}

function buildStringLiteral(rawString, loc) {
  let inner = rawString.slice(1, -1);
  inner = inner.replace(/\\'/g, "'");
  inner = inner.replace(/\\n/g, '\n');
  inner = inner.replace(/\\t/g, '\t');
  inner = inner.replace(/\\\\/g, '\\');
  return withLoc({
    type: 'StringLiteral',
    value: inner
  }, loc);
}

// ─── Statements ─── \\

function buildAssignmentStatement(left, right, stmtLoc, exprLoc) {
  return withLoc({
    type: 'ExpressionStatement',
    expression: withLoc({
      type: 'AssignmentExpression',
      operator: '=',
      left: left,
      right: right
    }, exprLoc)
  }, stmtLoc);
}

function buildIfStatement(test, consequent, alternate, loc) {
  return withLoc({
    type: 'IfStatement',
    test: test,
    consequent: consequent,
    alternate: alternate || null
  }, loc);
}

function buildWhileStatement(test, body, loc) {
  return withLoc({
    type: 'WhileStatement',
    test: test,
    body: body
  }, loc);
}

function buildDoWhileStatement(body, test, loc) {
  return withLoc({
    type: 'DoWhileStatement',
    body: body,
    test: test
  }, loc);
}

function buildBreakStatement(loc) {
  return withLoc({ type: 'BreakStatement', label: null }, loc);
}

// Builder function for print statements (converts to console.log)
function buildPrintStmt(expression, loc) {
  return withLoc({
    type: 'ExpressionStatement',
    expression: withLoc({
      type: 'CallExpression',
      callee: withLoc({
        type: 'MemberExpression',
        object: buildSystemIdentifier('console', loc),
        property: buildSystemIdentifier('log', loc),
        computed: false,
        optional: null
      }, loc),
      arguments: [expression]
    }, loc)
  }, loc);
}

// ─── Type helpers / initialisation ─── \\

// Helper function to extract basic type and array dimensions from a type node
function extractTypeInfo(typeNode) {
  const dimensions = [];
  let current = typeNode;
  while (current && current.kind === 'array') {
    dimensions.push(current.size);
    current = current.elementType;
  }
  return {
    dimensions: dimensions,
    basicType: current
  };
}

// Helper function to generate default value expression based on type
function getDefaultValue(basicTypeNode) {
  if (!basicTypeNode) {
    return {
      type: 'NumericLiteral',
      value: 0
    };
  }
  switch (basicTypeNode.kind) {
    case 'number': return {
      type: 'NumericLiteral',
      value: 0
    };
    case 'boolean': return {
      type: 'BooleanLiteral',
      value: false
    };
    case 'string': return {
      type: 'StringLiteral',
      value: ''
    };
    default: return {
      type: 'NumericLiteral',
      value: 0
    };
  }
}

// Helper function to generate array initialization (ES5-compatible)
function generateArrayInit(dimensions, basicTypeNode) {
  const defaultValue = getDefaultValue(basicTypeNode);
  
  // Scalar: no dimensions → return default value directly
  if (dimensions.length === 0) {
    return defaultValue;
  }
  
  let init = defaultValue;
  
  // Build from innermost to outermost dimension
  for (let i = dimensions.length - 1; i >= 0; i--) {
    const size = dimensions[i];
    init = {
      type: 'CallExpression',
      callee: {
        type: 'MemberExpression',
        object: { type: 'Identifier', name: 'Array' },
        property: { type: 'Identifier', name: 'from' },
        computed: false
      },
      arguments: [
        {
          type: 'ObjectExpression',
          properties: [{
            type: 'ObjectProperty',
            key: { type: 'Identifier', name: 'length' },
            value: { type: 'NumericLiteral', value: size },
            computed: false,
            shorthand: false
          }]
        },
        {
          type: 'ArrowFunctionExpression',
          params: [],
          body: init,
          expression: true
        }
      ]
    };
  }
  
  return init;
}

// Export all functions
module.exports = {
  toLoc,
  buildProgram,
  buildBlock,
  buildDecl,
  buildBasicType,
  buildArrayType,
  buildAssignmentStatement,
  buildIfStatement,
  buildWhileStatement,
  buildDoWhileStatement,
  buildBreakStatement,
  buildPrintStmt,
  buildMemberExpression,
  buildIdentifier,
  buildBinary,
  buildUnary,
  buildNumericLiteral,
  buildStringLiteral,
  buildBooleanLiteral,
  extractTypeInfo,
};
