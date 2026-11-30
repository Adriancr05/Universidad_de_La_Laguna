/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Feb 24 2026
 * @desc Collatz pseudo-sequences
 *       Given x, y and a starting number n, compute the length of the cycle
 *       reached by applying the above algorithm. For example, if x = 1, y = 5
 *       and n = 8, then the defined sequence is 8, 5, 20, 11, 38, 20, 11, 38...
 *       so the cycle has length 3.
 * @see {@link https://jutge.org/problems/P91173_en}
 */

'use strict';

/**
 * Executes an extended version of the Collatz algorithm with customizable
 * parameters for division/multiplication operations.
 * @param {number} x - Value to add after division when the number is even
 * @param {number} y - Value to add after multiplication when the number is odd
 * @param {number} n - Starting number for the sequence
 * @returns {number} - Detected cycle length, 1 if n = 0, or the number if it
 *                     exceeds the limit
 */
function collatzExtension(x: number, y: number, n: number): number {
  if (n === 0) return 1;
  let sequence: number[] = [n];
  while (n >= 1 && n <= 1000000) {
    if (n % 2 === 0) {
      n = n / 2 + x;
    } else {
      n = 3 * n + y;
    }
    const index = sequence.findIndex((num) => num == n);
    if (index != -1) return sequence.length - index;
    sequence.push(n)
  }
  return n;
}

/**
 * Sets up and handles reading data from standard input.
 * Reads lines, processes them, and displays results.
 */
function processInputCollatzExtension(): void {
  const readline = require('readline');
  const lineReader = readline.createInterface({
    input: process.stdin,
    output: process.stdout,
    terminal: false,
  });
  lineReader.on('line', (line: string) => {
    const numbers: number[] = line.trim().split(' ').map(Number);
    console.log(collatzExtension(numbers[0], numbers[1], numbers[2]));
  });
  lineReader.on('close', () => {
    process.exit(0);
  });
}

processInputCollatzExtension();