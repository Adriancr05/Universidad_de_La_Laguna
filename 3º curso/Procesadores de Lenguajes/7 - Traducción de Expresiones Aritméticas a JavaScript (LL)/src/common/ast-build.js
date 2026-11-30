/**
 * Converts a Jison location object to an Espree location object.
 *   "loc": { "start": { "line": 1, "column": 0 }, "end": { "line": 1, "column": 3 } },
 * @param {*} jloc 
 */
function L(jloc, { input, offsets }) {
  return {
    start: offsets[jloc.first_line-1] + jloc.first_column,
    end: offsets[jloc.last_line-1] + jloc.last_column,
    loc: {
      start: {
        line: jloc.first_line,
        column: jloc.first_column
      },
      end: {
        line: jloc.last_line,
        column: jloc.last_column
      }
    }
  };
}

/**
 * Computes the offsets of each line in the input string.
 */
function computeLineOffsets(input) {
  let offsets = [];
  let lines = input.split('\n');
  let offset = 0;
  for (let i = 0; i < lines.length; i++) {
      offsets.push(offset);
      offset += lines[i].length + 1;
  }
  return offsets;
}

function buildRoot(expression, loc) {
  return {
    type: "Program",
    loc,
    body: [
      {
        type: "ExpressionStatement",
        expression: {
          type: "CallExpression",
          callee: {
            type: "MemberExpression",
            object: { type: "Identifier", name: "console" },
            property: { type: "Identifier", name: "log" },
            computed: false
          },
          arguments: [expression]
        }
      }
    ],
    sourceType: "module"
  };
}

function buildLiteral(n, loc) {
  return {
    type: "Literal",
    loc,
    value: n,
    raw: n.toString()
  };
}

function buildBinaryExpression(left, right, operator, loc,) {
  return {
    type: "BinaryExpression",
    loc,
    operator: operator,
    left: left,
    right: right
  };
}

function buildUnaryExpression(operator, argument, loc) {
  return {
    type: "UnaryExpression",
    loc,
    operator: operator,
    prefix: true,
    argument: argument
  };
}


function buildCallExpression(functionName, args, loc) {
  return {
    type: "CallExpression",
    loc,
    callee: {
      type: "Identifier",
      name: functionName
    },
    arguments: args
  };
}

function buildMemberCallExpression(obj, method, args, loc) {
  return {
    type: "CallExpression",
    loc,
    callee: {
      type: "MemberExpression",
      object: { type: "Identifier", name: obj },
      property: { type: "Identifier", name: method },
      computed: false
    },
    arguments: args
  };
}

module.exports = {
  L,
  computeLineOffsets,
  buildLiteral,
  buildBinaryExpression,
  buildUnaryExpression,
  buildCallExpression,
  buildMemberCallExpression,
  buildRoot
};