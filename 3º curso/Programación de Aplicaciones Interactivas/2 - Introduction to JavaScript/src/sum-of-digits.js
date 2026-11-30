/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Feb 02 2026
 * @desc Sum of digits
 *       The program reads several numbers and prints the sum of the digits of
 *       each one. The program reads lines containing numbers (one number on
 *       each line) and prints the sum of the digits of each number.
 * @see {@link https://jutge.org/problems/P33839}
 */

'use strict';

function sumOfDigits(number) {
  let sum = 0;
  while (number > 0) {
    sum += number % 10;
    number = Math.trunc(number / 10);
  }
  return sum;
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
    console.log(`The sum of the digits of ${number} is ${sumOfDigits(number)}.`);
  });

  lineReader.on('close', () => {
    process.exit(0);
  });
}

processInput();
