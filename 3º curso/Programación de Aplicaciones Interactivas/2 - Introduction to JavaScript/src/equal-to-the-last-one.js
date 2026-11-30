/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Feb 02 2026
 * @desc Equal to the last one
 *       The program reads a non-empty sequence of integer numbers,
 *       and tells how many of them are equal to the last one.
 * @see {@link https://jutge.org/problems/P14130_en}
 */

'use strict';

function countRepetitions(number, sequence) {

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
    console.log();
  });
  lineReader.on('close', () => {
    process.exit(0);
  });
}

processInput();
