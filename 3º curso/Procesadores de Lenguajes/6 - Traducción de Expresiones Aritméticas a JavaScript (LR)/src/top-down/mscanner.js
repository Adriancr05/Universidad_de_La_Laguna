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

    mark() { // line and column
        return { line: this.line, column: this.column };
    }

    advance() { // line counter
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
        /* fill here */
    }
        
}
