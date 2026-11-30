#!/usr/bin/env node
const fs = require('fs');
const p = require("../../dist/parser").parser;
const { computeLineOffsets } = require("./ast-build");

const estraverse = require("estraverse");
const exportedSupportIdentifiers = Object.keys(require("./support-lib.js")); // [ power, factorial ]

const escodegen = require('escodegen');

function renderFile(templatePath, data) {
    let template = fs.readFileSync(templatePath, 'utf-8');
    // Replace {{key{{ with ${key} for easier processing
    for (const key of Object.keys(data)) {
        template = template.replace(new RegExp(`\\{\\{\\s*${key}\\s*\\}\\}`, 'g'), `${data[key]}`);
    }
    return template;
}

function generateCode(dependencies, ast) {
  const code = escodegen.generate(ast);

  if (dependencies.length === 0) return code;

  let root = __dirname;
  return renderFile(`${root}/template.js.template`, { root, code, dependencies });
}

const findUsedFunctions = function (ast) {
  const usedSupportFunctions = new Set();
  estraverse.traverse(ast, {
    enter: function (node, _ ) {
      if (node.type === "Identifier" && exportedSupportIdentifiers.includes(node.name)) {
        usedSupportFunctions.add(node.name)
      }
    },
  });
  return Array.from(usedSupportFunctions);
};

function writeOutput(outputFile, output, options) {

  if (options?.verbose) { 
    console.log(output);
  }

  if (!outputFile) return output;
  fs.writeFileSync(outputFile, output)
  return output;
}

module.exports = function transpile(inputFile, options) {
  let outputFile = options?.output;
  try {
    let input = fs.readFileSync(inputFile, 'utf-8');
    let offsets = computeLineOffsets(input);
    //console.log(offsets)
    p.yy = { input, offsets }      
    debugger;                       // pass input and offsets to parser
    const ast = p.parse(input);                           // lexical and syntax analysis
    if (options?.ast) { console.log(JSON.stringify(ast, null, 2)) } // show the AST
  
    const dependencies = findUsedFunctions(ast);          // semantic analysis
    
    const output = generateCode(dependencies, ast); // code generation
  
    return writeOutput(outputFile, output, options);         // output
  } catch (e) {
    console.error(e.message);
    throw e;
  }
}

