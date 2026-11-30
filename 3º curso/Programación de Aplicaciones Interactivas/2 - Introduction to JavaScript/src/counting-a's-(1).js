/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Feb 02 2026
 * @desc Counting a's (1)
 *       The program that reads a sequence of characters ended with a period
 *       and prints the number of letters ‘a’ in the sequence.
 * @see {@link https://jutge.org/problems/P97969}
 */

'use strict';

function countA(line) {
  let counter = 0;
  for (let i = 0; i < line.length; i++) {
    if (line[i] === 'a') counter++;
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
    const trimmedLine = line.trim();
    console.log(countA(trimmedLine));
  });

  lineReader.on('close', () => {
    process.exit(0);
  });
}

processInput();
