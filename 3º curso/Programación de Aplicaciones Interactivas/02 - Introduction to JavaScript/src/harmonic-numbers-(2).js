/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Feb 02 2026
 * @desc Harmonic numbers (2)
 *       The program reads a sequence of characters ended in a dot
 *       and tells if the sequence has any lowercase ‘a’ or not.
 * @see {@link https://jutge.org/problems/P75149}
 */

'use strict';

function harmonicNumber(number) {
  let result = 0;
  for (let i = 1; i <= number; i++) {
    result += (1 / n);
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
    const numbers = line.trim().split(' ');
    console.log(harmonicNumber(+numbers[0]) - harmonicNumber(+numbers[1]));
  });
  lineReader.on('close', () => {
    process.exit(0);
  });
}

processInput();