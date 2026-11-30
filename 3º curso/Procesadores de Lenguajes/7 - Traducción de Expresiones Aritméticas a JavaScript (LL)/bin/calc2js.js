#!/usr/bin/env node

const { program } = require("commander");
const { version } = require("../package.json");
const transpile = require("../src/common/transpile.js");
const run = require("../src/common/run.js");

program
  .version(version)
  .showSuggestionAfterError(true)

program
  .command("transpile")
  .argument("<filename>", 'file with the original code')
  .option("-o, --output <filename>", "file in which to write the output")
  .option("-v --verbose", "show the generated code")
  .option("-a --ast", "show the AST")
  .description("transpiles the input to JavaScript")
  .action((filename, options) => {
    transpile(filename, options);
  });

program
  .command("run")
  .argument("<filename>", 'file with the original code')
  .description("transpiles and run the resulting JS code")
  .option("-v --verbose", "show the generated code")
  .action((filename, options) => {
    run(filename, options);
  });

program.parse(process.argv);

