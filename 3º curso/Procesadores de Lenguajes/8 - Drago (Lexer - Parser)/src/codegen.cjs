/* JavaScript code generation using Babel generator */

const generate = require("@babel/generator").default;

/**
 * Generates JavaScript source code from a Babel-compatible AST
 * @param {object} ast         - The Babel AST (must have type 'File' or 'Program')
 * @param {object} options     - Options forwarded to @babel/generator
 * @param {string} source      - Original source text (used for source maps)
 * @param {string} sourceFile  - Original source file name (used for source maps)
 * @returns {{code: string, map: object|null}} - The generated JavaScript source code
 */
function generateJavaScript(ast, options = {}, source = '', sourceFile = '') {
  if (!ast) {
    throw new Error('No AST provided to generateJavaScript');
  }
  
  const root = ast.type === 'File' ? ast : {
    type: 'File',
    program: ast,
    errors: []
  };

  const result = generate(
    root,
    {
      sourceMaps: false,
      retainLines: false,
      compact: false,
      ...options,
    },
    source
  );

  return { code: result.code };
}

module.exports = generateJavaScript;
