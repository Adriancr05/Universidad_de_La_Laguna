/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Feb 02 2026
 * @desc Intervals (1)
 *       Given two intervals, the program computes the interval corresponding
 *       to their intersection, or tells that it is empty.
 * @see {@link https://jutge.org/problems/P51126}
 */

'use strict';

function calcInterval(intervals) {
  let min = intervals[0] > intervals[2] ? intervals[0] : intervals[2];
  let max = intervals[1] < intervals[3] ? intervals[1] : intervals[3];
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
    console.log(calcInterval(intervals));
  });

  lineReader.on('close', () => {
    process.exit(0);
  });
}

processInput();
