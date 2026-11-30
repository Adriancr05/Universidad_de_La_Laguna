const traverse = require('@babel/traverse').default;
const { binaryRules } = require('./type-rules.cjs');
const { createError, formatTypeMismatch } = require('./error-builder.cjs');
const { resultType, canAssign, promoteComparable, promoteAdditive } = require('./type-promotions.cjs');
const { INT, FLOAT, BOOL, CHAR, ERROR_TYPE, isNumeric, isScalarNumeric, isScalar, isComparable, isErrorType, sameType, typeToString } = require('./types.cjs');

/** Map a basicType node kind/baseType to a canonical baseType string. */
function kindToBaseType(node) {
  if (!node) return 'unknown';
  const bt = (node.baseType || '').trim();
  if (bt === 'int' || bt === 'float' || bt === 'bool' || bt === 'char') return bt;
  switch (node.kind) {
    case 'number':  return 'int';
    case 'boolean': return 'bool';
    case 'string':  return 'char';
    case 'unknown': return 'float';
    default:        return 'unknown';
  }
}

/** Convert an AST typeNode into {baseType, dimensions}. */
function normalizeTypeNode(typeNode) {
  if (!typeNode) return null;
  if (typeNode.baseType !== undefined && Array.isArray(typeNode.dimensions)) {
    if (typeNode.baseType === 'unknown') {
      return { baseType: 'float', dimensions: typeNode.dimensions };
    }
    return typeNode;
  }
  const dimensions = [];
  let current = typeNode;
  while (current && current.kind === 'array') {
    dimensions.push(current.size);
    current = current.elementType;
  }
  const baseType = kindToBaseType(current);
  return { baseType, dimensions };
}

class TypeChecker { 
  constructor(ast) {
    this.ast = ast;
    this.errors = [];
  }

  error(node, msg, prepend = false) {
    const error = createError(msg, node.loc, 'Type');
    if (prepend) {
      this.errors.unshift(error);
    } else {
      this.errors.push(error);
    }
  }

  literalType(path) {
    path.node._type = Number.isInteger(path.node.value) ? INT : FLOAT;
  }

  stringLiteralType(path) {
    path.node._type = CHAR;
  }

  identifierType(path) {
    const node = path.node;
    if (node.name && node.name.startsWith('$') && node._symbolEntry) {
      node._type = normalizeTypeNode(node._symbolEntry.type) || ERROR_TYPE;
    } else if (node.name && !node.name.startsWith('$')) {
      // Built-in or non-variable identifiers: ignore
    } else {
      node._type = ERROR_TYPE;
    }
  }

  variableDecl(path) {
    let node = path.node;
    const t = node.typeNode;
    const normalizedType = normalizeTypeNode(t) || ERROR_TYPE;
    node._type = normalizedType;
    const decl = node.declarations && node.declarations[0];
    if (decl && decl.id && decl.id.name) {
      const varName = decl.id.name.startsWith('$')
        ? decl.id.name.slice(1)
        : decl.id.name;
      const parentNode = path.parent;
      if (parentNode && parentNode._drgScope) {
        const entry = parentNode._drgScope.symbols.get(varName);
        if (entry) entry.type = normalizedType;
      }
    }
  }

  assignmentType(path) {
    const node = path.node;
    const left = node.left._type;
    const right = node.right._type;
    if (!left || !right || isErrorType(left) || isErrorType(right)) {
      node._type = ERROR_TYPE;
      return;
    }
    if (!canAssign(left, right)) {
      this.error(node, formatTypeMismatch(typeToString(left), typeToString(right), 'assignment'));
      node._type = ERROR_TYPE;
    } else {
      node._type = left;
    }
  }

  unaryType(path) {
    const node = path.node;
    const argType = node.argument._type;
    if (!argType || isErrorType(argType)) {
      node._type = ERROR_TYPE;
      return;
    }
    if (node.operator === '!') {
      if (argType.baseType !== 'bool' || !isScalar(argType)) {
        this.error(node,
          `Logical NOT requires a scalar boolean operand, got '${typeToString(argType)}'`);
        node._type = ERROR_TYPE;
      } else {
        node._type = BOOL;
      }
    } else if (node.operator === '-') {
      if (!isScalarNumeric(argType)) {
        this.error(node,
          `Unary minus requires a numeric scalar operand, got '${typeToString(argType)}'`);
        node._type = ERROR_TYPE;
      } else {
        node._type = argType;
      }
    } else {
      node._type = argType;
    }
  }

  binaryType(path) {
    const node = path.node;
    const op = node.operator === '===' ? '=='
             : node.operator === '!==' ? '!='
             : node.operator;
    const L = node.left._type;
    const R = node.right._type;
    const rule = binaryRules[op];

    if (!L || !R || isErrorType(L) || isErrorType(R)) {
      node._type = ERROR_TYPE;
      return;
    }
    if (!rule) {
      node._type = ERROR_TYPE;
      return;
    }

    switch (rule.kind) {
      case 'additive': {
        if (!isScalar(L) || !isScalar(R)) {
          this.error(node,
            `Arithmetic operator ${op} requires scalar numeric operands, got ${typeToString(L)} ${op} ${typeToString(R)}`);
          node._type = ERROR_TYPE;
          return;
        }
        const promoted = promoteAdditive(L, R);
        if (!promoted) {
          this.error(node,
            `Arithmetic operator ${op} requires scalar numeric operands, got ${typeToString(L)} ${op} ${typeToString(R)}`);
          node._type = ERROR_TYPE;
        } else {
          node._type = promoted;
        }
        break;
      }
      case 'numeric': {
        if (!isScalarNumeric(L) || !isScalarNumeric(R)) {
          this.error(node,
            `Arithmetic operator ${op} requires scalar numeric operands, got ${typeToString(L)} ${op} ${typeToString(R)}`);
          node._type = ERROR_TYPE;
          return;
        }
        node._type = resultType(L, R) || ERROR_TYPE;
        break;
      }
      case 'comparable': {
        if (!isScalar(L) || !isScalar(R)) {
          this.error(node,
            `Relational operator '${op}' requires scalar operands, got '${typeToString(L)}' and '${typeToString(R)}'`);
          node._type = ERROR_TYPE;
          return;
        }
        const promoted = promoteComparable(L, R);
        if (!promoted) {
          const charMixed = (L.baseType === 'char') !== (R.baseType === 'char');
          if (charMixed) {
            this.error(node,
              `Cannot mix incompatible types '${typeToString(L)}' and '${typeToString(R)}' with operator '${op}'`);
          } else {
            this.error(node,
              `Relational operator '${op}' cannot compare '${typeToString(L)}' and '${typeToString(R)}'`);
          }
          node._type = ERROR_TYPE;
        } else {
          node._type = BOOL;
        }
        break;
      }
      case 'equality': {
        const lScalar = isScalar(L);
        const rScalar = isScalar(R);
        if (lScalar && rScalar) {
          if (!canAssign(L, R) && !canAssign(R, L)) {
            this.error(node,
              `Equality operator '${op}' cannot compare '${typeToString(L)}' and '${typeToString(R)}'`);
            node._type = ERROR_TYPE;
          } else {
            node._type = BOOL;
          }
        } else if (!lScalar && !rScalar) {
          if (!sameType(L, R)) {
            this.error(node,
              `Array types must match for comparison: ${typeToString(L)} ${op} ${typeToString(R)}`);
            node._type = ERROR_TYPE;
          } else {
            node._type = BOOL;
            node._arrayEquality = true;
            node._arrayEqualityNegated = (op === '!=');
          }
        } else {
          this.error(node,
            `Cannot compare array with non-array: '${typeToString(L)}' and '${typeToString(R)}'`);
          node._type = ERROR_TYPE;
        }
        break;
      }
      case 'boolean': {
        if (L.baseType !== 'bool' || !isScalar(L) || R.baseType !== 'bool' || !isScalar(R)) {
          this.error(node,
            `Boolean operator '${op}' requires scalar boolean operands, got '${typeToString(L)}' and '${typeToString(R)}'`);
          node._type = ERROR_TYPE;
        } else {
          node._type = BOOL;
        }
        break;
      }
      default: node._type = ERROR_TYPE;
    }
  }

  memberType(path) {
    const node = path.node;
    const objType = node.object._type;
    const idxType = node.property._type;

    if (!objType || isErrorType(objType)) {
      node._type = ERROR_TYPE;
      return;
    }

    if (!idxType || idxType.baseType !== 'int' || !isScalar(idxType)) {
      const got = idxType ? typeToString(idxType) : 'unknown';
      this.error(node, `Array index must be integer, not ${got}`);
      node._type = ERROR_TYPE;
      return;
    }

    if (objType.baseType === 'char' && isScalar(objType)) {
      node._type = CHAR;
      return;
    }

    if (!objType.dimensions || objType.dimensions.length === 0) {
      this.error(node, `Cannot index a non-array type '${typeToString(objType)}'`);
      node._type = ERROR_TYPE;
      return;
    }

    node._type = { baseType: objType.baseType, dimensions: objType.dimensions.slice(1) };
  }

  // Shared type checking logic for if/while/do-while conditions
  statementType(path) {
    const node = path.node;
    const testNode = node.test;
    const condType = testNode._type;
    if (testNode.type === 'AssignmentExpression') {
      this.error(testNode, `Condition must be boolean`, true);
      return;
    }
    if (!condType || isErrorType(condType)) return;
    if (condType.baseType !== 'bool' || !isScalar(condType)) {
      this.error(testNode, `Condition must be boolean`);
    }
  }
}

/**
 * @param {*}   - The ast as decorated by scope analysis. It should have symbol entries for all identifiers.
 * @returns any - The AST decorated with type information and any type errors found during checking.
 */
function typeCheck(ast) {
  const checker = new TypeChecker(ast);
  traverse(ast, {
    noScope: true,
    NumericLiteral: {
      exit(path) {
        checker.literalType(path);
      }
    },
    BooleanLiteral: {
      exit(path) {
        path.node._type = BOOL;
      }
    },
    StringLiteral: {
      exit(path) {
        checker.stringLiteralType(path);
      }
    },
    Identifier: {
      exit(path) {
        checker.identifierType(path);
      }
    },
    VariableDeclaration: {
      exit(path) {
        checker.variableDecl(path);
      }
    },
    AssignmentExpression: {
      exit(path) {
        checker.assignmentType(path);
      }
    },
    UnaryExpression: {
      exit(path) {
        checker.unaryType(path);
      }
    },
    BinaryExpression: {
      exit(path) {
        checker.binaryType(path);
      }
    },
    LogicalExpression: {
      exit(path) {
        checker.binaryType(path);
      }
    },
    MemberExpression: {
      exit(path) {
        checker.memberType(path);
      }
    },
    IfStatement: {
      exit(path) {
        checker.statementType(path);
      }
    },
    WhileStatement: {
      exit(path) {
        checker.statementType(path);
      }
    },
    DoWhileStatement: {
      exit(path) {
        checker.statementType(path);
      }
    },
  });
  ast._typeErrors = checker.errors;
  return ast;
}

module.exports = {
  typeCheck,
  TypeChecker
};
