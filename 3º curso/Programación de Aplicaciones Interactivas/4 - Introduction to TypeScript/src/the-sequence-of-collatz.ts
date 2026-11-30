/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Feb 24 2026
 * @desc The sequence of Collatz
 *       The program prints the number of steps that it takes to reach 1 for
 *       every given n following the conjectured of Collatz.
 * @see {@link https://jutge.org/problems/P80660}
 */

'use strict';

/**
 * Calculates the number of steps needed for a number to reach 1
 * following the Collatz conjecture.
 * @param {number} number - Positive integer to start from
 * @returns {number} Number of steps until reaching 1
 */
function countCollatzSteps(number: number): number {
  let counter: number = 0;
  while (number > 1) {
    number = number % 2 === 0 ? number / 2 : 3 * number + 1;
    counter++;
  }
  return counter;
}

/**
 * Sets up and handles reading data from standard input.
 * Reads lines, processes them, and displays results.
 */
function processInputCollatz(): void {
  const readline = require('readline');
  const lineReader = readline.createInterface({
    input: process.stdin,
    output: process.stdout,
    terminal: false,
  });
  lineReader.on('line', (line: string) => {
    const number: number = +line.trim();
    console.log(countCollatzSteps(number));
  });
  lineReader.on('close', () => {
    process.exit(0);
  });
}

processInputCollatz();