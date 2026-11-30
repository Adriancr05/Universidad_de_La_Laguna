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
