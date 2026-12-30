/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Feb 10 2026
 * @desc Approximation of e
 *       For every given natural number n, the program prints the approximation
 *       of e that we get by adding the n first terms of the series above.
 * @see {@link https://jutge.org/problems/P11916_en}
 */

'use strict';

function factorial(number) {
  if (number === 0 || number === 1) return 1;
  let result = 1;
  for (let i = 1; i <= number; i++) result *= i;
  return result;
}

function approximationOfe(number) {
  let approximationOfe = 0;
  for (let i = 0; i < number; i++) approximationOfe += (1 / factorial(i));
  return approximationOfe.toFixed(10);
}

function processInput() {
  const readline = require('readline');
  const lineReader = readline.createInterface({
    input: process.stdin,
    output: process.stdout,
    terminal: false,
  });
  lineReader.on('line', (line) => {
    const number = +line.trim();
    console.log(`With ${number} term(s) we get ${approximationOfe(number)}.`);
  });
  lineReader.on('close', () => {
    process.exit(0);
  });
}

processInput();
