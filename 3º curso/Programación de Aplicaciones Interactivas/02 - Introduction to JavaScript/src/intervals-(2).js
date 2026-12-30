/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Feb 02 2026
 * @desc Intervals (2)
 *       Given two intervals, the program tells if one is inside the other.
 * @see {@link https://jutge.org/problems/P56559_en}
 */

'use strict';

function isInside(aLower, aUpper, bLower, bUpper) {
  if (aLower === bLower && aUpper === bUpper) return '=';
  if (aLower >= bLower && aUpper <= bUpper) return '1';
  if (aLower <= bLower && aUpper >= bUpper) return '2';
  else return '?';
}

function processInput() {
  const readline = require('readline');
  const lineReader = readline.createInterface({
    input: process.stdin,
    output: process.stdout,
    terminal: false,
  });
  lineReader.on('line', (line) => {
    const intervals = line.trim().split(/\s+/, 4);
    console.log(isInside(...intervals));
  });
  lineReader.on('close', () => {
    process.exit(0);
  });
}

processInput();
