/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Feb 02 2026
 * @desc How many seconds are they?
 *       The program converts to seconds a given amount of years, days, hours,
 *       minutes and seconds.
 * @see {@link https://jutge.org/problems/P70955}
 */

'use strict';

function calcSeconds(numbers) {
  return numbers[0] * 31536000 + numbers[1] * 86400 + numbers[2] * 3600 +
         numbers[3] * 60 + +numbers[4];
}

function processInput() {
  const readline = require('readline');

  const lineReader = readline.createInterface({
    input: process.stdin,
    output: process.stdout,
    terminal: false,
  });

  lineReader.on('line', (line) => {
    const numbers = line.trim().split(' ', 5);
    console.log(calcSeconds(numbers));
  });

  lineReader.on('close', () => {
    process.exit(0);
  });
}

processInput();
