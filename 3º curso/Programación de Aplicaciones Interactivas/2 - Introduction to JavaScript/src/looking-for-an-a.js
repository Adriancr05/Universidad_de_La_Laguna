/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Feb 02 2026
 * @desc Equal to the last one
 *       The program reads a sequence of characters ended in a dot
 *       and tells if the sequence has any lowercase ‘a’ or not.
 * @see {@link https://jutge.org/problems/P75149}
 */

'use strict';

function isThereAnA(line) {
  for (let letter of line) {
    if (letter === 'a') return true;
  }
  return false;
}

function processInput() {
  const readline = require('readline');
  const lineReader = readline.createInterface({
    input: process.stdin,
    output: process.stdout,
    terminal: false,
  });
  lineReader.on('line', (line) => {
    const intervals = line.trim();
    console.log(isThereAnA(line) ? 'yes' : 'no');
  });
  lineReader.on('close', () => {
    process.exit(0);
  });
}

processInput();
