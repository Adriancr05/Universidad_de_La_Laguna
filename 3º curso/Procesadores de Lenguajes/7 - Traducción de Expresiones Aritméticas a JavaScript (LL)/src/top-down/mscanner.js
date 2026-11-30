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
