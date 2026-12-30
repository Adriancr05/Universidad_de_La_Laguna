/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Feb 02 2026
 * @desc Integer division and remainder of two natural numbers
 *       The program reads two natural numbers a and b, with b > 0, and prints
 *       the integer division d and the remainder r of a divided by b.
 * @see {@link https://jutge.org/problems/P48107_en}
 */

'use strict';

function integerDivision(dividend, divider) {
  console.log(`${Math.trunc(dividend / divider)} ${dividend % divider}`);
}

function processInput() {
  const readline = require('readline');

  const lineReader = readline.createInterface({
    input: process.stdin,
    output: process.stdout,
    terminal: false,
  });

  lineReader.on('line', (line) => {
    const numbers = line.trim().split(' ', 2);
    integerDivision(numbers[0], numbers[1]);
  });

  lineReader.on('close', () => {
    process.exit(0);
  });
}

processInput();
