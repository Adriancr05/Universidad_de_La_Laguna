# Práctica 7 - Traducción de Expresiones Aritméticas a JavaScript

## 1. Implementar un analizador sintáctico descendente siguiendo la especificación de la gramática de la SDD

El analizador léxico se encuentra en el fichero `scanner.js`:

```js
/* To compute the start and end locations of a node in the AST */
module.exports = class Lexer {
  constructor(input) {
    this.input = input;
    this.length = input.length;
    this.index = 0;
    this.line = 1;
    this.column = 0;
  }

  currentChar() {
    return this.input[this.index];
  }

  // line and column
  mark() {
    return { line: this.line, column: this.column };
  }

  // line counter
  advance() {
    const char = this.input[this.index++];
    if (char === '\r') {
      if (this.input[this.index] === '\n') {
        this.index += 1;
      }
      this.line += 1;
      this.column = 0;
    } else if (char === '\n') {
      this.line += 1;
      this.column = 0;
    } else {
      this.column += 1;
    }
    return char;
  }

  buildToken(type, value, start, end) {
    return {
      type,
      value,
      loc: {
        first_line: start.line,
        first_column: start.column,
        last_line: end.line,
        last_column: end.column
      }
    };
  }

  nextToken() {
    // skip whitespaces
    while (this.index < this.length && /\s/.test(this.currentChar())) {
      this.advance();
    }

    // EOF
    if (this.index >= this.length) {
      return this.buildToken('EOF', null, this.mark(), this.mark());
    }

    const start = this.mark();
    const char = this.currentChar();

    // numbers
    if (/[0-9]/.test(char)) {
      let num = '';
      while (this.index < this.length && /[0-9]/.test(this.currentChar())) {
        num += this.advance();
      }
      return this.buildToken('NUMBER', Number(num), start, this.mark());
    }

    // sin / cos
    if (/[a-zA-Z]/.test(char)) {
      let word = '';
      while (this.index < this.length && /[a-zA-Z]/.test(this.currentChar())) {
        word += this.advance();
      }
      if (word === 'sin' || word === 'cos') {
        return this.buildToken('TRIG', word, start, this.mark());
      }
      throw new Error(`Unknown identifier: ${word}`);
    }

    // operators
    this.advance();
    const end = this.mark();
    switch (char) {
      case '+': return this.buildToken('PLUS',   '+', start, end);
      case '-': return this.buildToken('MINUS',  '-', start, end);
      case '*':
        if (this.index < this.length && this.currentChar() === '*') {
          this.advance();
          return this.buildToken('POW', '**', start, this.mark());
        }
        return this.buildToken('TIMES', '*', start, end);
      case '/': return this.buildToken('DIV',    '/', start, end);
      case '^': return this.buildToken('POW',    '^', start, end);
      case '!': return this.buildToken('BANG',   '!', start, end);
      case '(': return this.buildToken('LPAREN', '(', start, end);
      case ')': return this.buildToken('RPAREN', ')', start, end);
      default:  throw new Error(`Unexpected character: ${ch}`);
    }
  }
}
```

El código del analizador sintáctico se encuentra en el fichero `mparser.js`:

```js
const Lexer = require("../src/top-down/mscanner.js");
const {
  L,
  computeLineOffsets,
  buildLiteral,
  buildBinaryExpression,
  buildUnaryExpression,
  buildCallExpression,
  buildMemberCallExpression,
  buildRoot
} = require('../src/common/ast-build.js');

// offsets contains the offsets of the beginning of each line in the input string
function parse(input, offsets) {
  const yy = { input, offsets };
  const lexer = new Lexer(input);

  let currentToken = lexer.nextToken();  // lookahead
  let lastToken = currentToken;          // last consumed token

  function consume(type) {
    if (currentToken.type !== type) {
      throw new Error(
        `Syntax error at line ${currentToken.loc.first_line}, ` +
        `column ${currentToken.loc.first_column}: ` +
        `expected '${type}' but got '${currentToken.type}' ('${currentToken.value}')`
      );
    }
    lastToken = currentToken;
    currentToken = lexer.nextToken();
    return lastToken;
  }

  // Builds an ESTree loc from two raw token locs (first_line/last_line format)
  function locFromTokens(startLoc, endLoc) {
    return L({
      first_line:   startLoc.first_line,
      first_column: startLoc.first_column,
      last_line:    endLoc.last_line,
      last_column:  endLoc.last_column
    }, yy);
  }

  // Builds an ESTree loc spanning from the start of leftNode to the end of rightNode
  function locFromNodes(leftNode, rightNode) {
    return L({
      first_line:   leftNode.loc.start.line,
      first_column: leftNode.loc.start.column,
      last_line:    rightNode.loc.end.line,
      last_column:  rightNode.loc.end.column
    }, yy);
  }

  // L → E eof
  function parseL() {
    const start = currentToken.loc;
    const e = parseAdditive();
    const eof = consume('EOF');
    const loc = locFromTokens(start, eof.loc);
    return buildRoot(e, loc);
  }

  // E → T E'
  // E' → + T E'1 | - T E'1 | ε
  function parseAdditive() {
    let left = parseMultiplicative();
    while (currentToken.type === 'PLUS' || currentToken.type === 'MINUS') {
      const op = currentToken.type === 'PLUS' ? '+' : '-';
      consume(currentToken.type);
      const right = parseMultiplicative();
      const loc = locFromNodes(left, right);
      left = buildBinaryExpression(left, right, op, loc);
    }
    return left;
  }

  // T → U T'
  // T' → * U T'1 | / U T'1 | ε
  function parseMultiplicative() {
    let left = parseUnary();
    while (currentToken.type === 'TIMES' || currentToken.type === 'DIV') {
      const op = currentToken.type === 'TIMES' ? '*' : '/';
      consume(currentToken.type);
      const right = parseUnary();
      const loc = locFromNodes(left, right);
      left = buildBinaryExpression(left, right, op, loc);
    }
    return left;
  }

  // U → - U' | P
  function parseUnary() {
      if (currentToken.type === 'MINUS') {
          const start = currentToken.loc;
          consume('MINUS');
          const u = parseUnary();
          const loc = L({
              first_line:   start.first_line,
              first_column: start.first_column,
              last_line:    u.loc.end.line,
              last_column:  u.loc.end.column
          }, yy);
          return buildUnaryExpression('-', u, loc);
      }
      return parsePower();
  }

  // P → F ↑ U | F
  function parsePower() {
    const f = parseFactorial();
    if (currentToken.type === 'POW') {
      consume('POW');
      const u = parseUnary();
      const loc = locFromNodes(f, u);
      return buildCallExpression('power', [f, u], loc);
    }
    return f;
  }

  // F → R F'
  // F' → ! F'1 | ε
  function parseFactorial() {
    let node = parsePrimary();
    while (currentToken.type === 'BANG') {
      const bang = consume('BANG');
      const loc = L({
          first_line:   node.loc.start.line,
          first_column: node.loc.start.column,
          last_line:    bang.loc.last_line,
          last_column:  bang.loc.last_column
      }, yy);
      node = buildCallExpression('factorial', [node], loc);
    }
    return node;
  }

  // R → trig ( E ) | ( E ) | number
  function parsePrimary() {
    const start = currentToken.loc;

    if (currentToken.type === 'TRIG') {
      const trigName = currentToken.value;  // 'sin' or 'cos'
      consume('TRIG');
      consume('LPAREN');
      const e = parseAdditive();
      const closeParen = consume('RPAREN');
      const loc = locFromTokens(start, closeParen.loc);
      return buildMemberCallExpression('Math', trigName, [e], loc);
    }

    if (currentToken.type === 'LPAREN') {
      consume('LPAREN');
      const e = parseAdditive();
      consume('RPAREN');
      return e;
    }

    if (currentToken.type === 'NUMBER') {
      const tok = consume('NUMBER');
      const loc = locFromTokens(start, tok.loc);
      return buildLiteral(tok.value, loc);
    }

    throw new Error(
      `Syntax error at line ${currentToken.loc.first_line}, ` +
      `column ${currentToken.loc.first_column}: ` +
      `unexpected token '${currentToken.type}' ('${currentToken.value}')`
    );
  }

  return parseL();
}

const parser = {
  yy: {},
  parse(input) {
    const { offsets } = this.yy;
    return parse(input, offsets);
  }
};

module.exports = { parser };
```

## 2. Implementar en el fichero `ast-build.js` las funciones auxiliares que construyen los objetos JSON

```js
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
```

## 3. Añadir ejemplos en el directorio `examples`

Añadimos un fichero de ejemplo `test-trig.calc`:

```
sin(1) + cos(0)
```

## 4. Añadir pruebas en el directorio `__tests__`

```js
test('evaluates trigonometric functions sin and cos', () => {
  run(fixture('test-trig.calc'));
  expect(logSpy).toHaveBeenCalledWith(Math.sin(1) + Math.cos(0)); // sin(1) + cos(0) ≈ 1.8414709848078965
});
```