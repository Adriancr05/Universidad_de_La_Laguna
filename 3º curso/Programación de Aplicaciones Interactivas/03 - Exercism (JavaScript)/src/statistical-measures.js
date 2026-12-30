/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Feb 10 2026
 * @desc Statistical measures
 *       The program reads non-empty sequences of real numbers and, for each
 *       sequence, prints its minimum, its maximum and its average.
 * @see {@link https://jutge.org/problems/P17179_en}
 */

'use strict';

function minMaxAverage(sequence) {
  let min = sequence[0];
  let max = sequence[0];
  let sum = 0;
  for (let number of sequence) {
    if (number < min) min = number;
    if (number > max) max = number;
    sum += number;
  }
  return [min, max, sum / sequence.length];
}

function processInput() {
  const readline = require('readline');
  const lineReader = readline.createInterface({
    input: process.stdin,
    output: process.stdout,
    terminal: false,
  });
  let data = [];
  lineReader.on('line', (line) => {
    data.push(...line.trim().split(/\s+/));
  });
  lineReader.on('close', () => {
    let idx = 0;
    const n = +data[idx++];
    for (let i = 0; i < n; i++) {
      const m = +data[idx++];
      const seq = [];
      for (let j = 0; j < m; j++) seq.push(+data[idx++]);
      const [min, max, avg] = minMaxAverage(seq);
      console.log(`${min.toFixed(4)} ${max.toFixed(4)} ${avg.toFixed(4)}`);
    }
  });
}

processInput();
