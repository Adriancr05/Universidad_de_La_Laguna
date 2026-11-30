
const transpile = require("./transpile.js")

/**
 * Transpiles filename and executes with node the resulting string
 * @param { string } filename 
 */
module.exports = function run(filename, options) {
  try {
    let output = transpile(filename);
    if (options?.verbose && output?.length) console.log(output);
    let result = eval(output);
    return result;
  } catch (e) {
    throw e;
  } 
}