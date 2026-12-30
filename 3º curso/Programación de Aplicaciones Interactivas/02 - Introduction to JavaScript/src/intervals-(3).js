/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Feb 02 2026
 * @desc Intervals (3)
 *       Given two intervals, the programs tells if one is inside the other,
 *       and computes the interval corresponding to their intersection, or
 *       tells that it is empty.
 * @see {@link https://jutge.org/problems/P89265_en}
 */

'use strict';

function isInside(aLower, aUpper, bLower, bUpper) {
  if (aLower === bLower && aUpper === bUpper) return '=';
  if (aLower >= bLower && aUpper <= bUpper) return '1';
  if (aLower <= bLower && aUpper >= bUpper) return '2';
  else return '?';
}

function intersection(aLower, aUpper, bLower, bUpper) {
  let min = aLower > bLower ? aLower : bLower;
  let max = aUpper < bUpper ? aUpper : bUpper;
  return min > max ? '[]' : '[' + min + ',' + max + ']';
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
    console.log(`${isInside(...intervals)} , ${intersection(...intervals)}`);
  });
  lineReader.on('close', () => {
    process.exit(0);
  });
}

processInput();
