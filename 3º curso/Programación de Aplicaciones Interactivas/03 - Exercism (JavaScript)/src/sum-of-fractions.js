/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Feb 10 2026
 * @desc Sum of fractions
 *       The program reads triples of natural numbers a, b and k, and for each
 *       one computes and prints the result of 1/a + 1/(a+k) + 1/(a+2k) + ...
 *       for all fractions with denominator smaller than or equal to b.
 * @see {@link https://jutge.org/problems/P67268_en}
 */

'use strict';

function sumOfFractions(a, b, k) {
  let result = 0;
  for (let i = 0; ; i++) {
    const denominator = a + i * k;
    if (denominator > b) break;
    result += 1 / denominator;
  }
  return result;
}

function processInput() {
  const readline = require('readline');
  const lineReader = readline.createInterface({
    input: process.stdin,
    output: process.stdout,
    terminal: false,
  });
  lineReader.on('line', (line) => {
    const numbers = line.trim().split(' ', 3).map(Number);
    console.log(sumOfFractions(...numbers).toFixed(4));
  });
  lineReader.on('close', () => {
    process.exit(0);
  });
}

processInput();
