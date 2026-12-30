/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Feb 02 2026
 * @desc The sequence of Collatz
 *       The program prints the number of steps that it takes to reach 1 for
 *       every given n following the conjectured of Collatz.
 * @see {@link https://jutge.org/problems/P80660}
 */

'use strict';

function countCollatzSteps(number) {
  let counter = 0;
  while (number > 1) {
    number = number % 2 === 0 ? number / 2 : 3 * number + 1;
    counter++;
  }
  return counter;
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
    console.log(countCollatzSteps(number));
  });

  lineReader.on('close', () => {
    process.exit(0);
  });
}

processInput();
