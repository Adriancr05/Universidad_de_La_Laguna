/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Feb 10 2026
 * @desc Reverse of sequences
 *       The program reads sequences of integer numbers, and prints each
 *       one reversing the order of its elements.
 * @see {@link https://jutge.org/problems/P67268_en}
 */

'use strict';

function reverseSequence(sequence) {
  if (sequence.length === 1) return [];
  else return sequence.slice(1).reverse();
}

function formatSequence(sequence) {
  let result = '';
  for (let number of sequence) result += (number + ' ');
  return result.trim();
}

function processInput() {
  const readline = require('readline');
  const lineReader = readline.createInterface({
    input: process.stdin,
    output: process.stdout,
    terminal: false,
  });
  lineReader.on('line', (line) => {
    const sequence = line.trim().split(/\s+/);
    console.log(formatSequence(reverseSequence(sequence)));
  });
  lineReader.on('close', () => {
    process.exit(0);
  });
}

processInput();
