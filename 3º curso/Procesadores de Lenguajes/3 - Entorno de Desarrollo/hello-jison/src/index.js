#!/usr/bin/env node
const parse = require("../dist/parser.js").parse;

if (process.argv.length >2) {
  console.log(parse(process.argv[2]));
  process.exit(0);
}

console.log(parse("hello"));
