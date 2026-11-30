/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Feb 24 2026
 * @desc Sum of fractions
 *       The program reads triples of natural numbers a, b and k, and for each
 *       one computes and prints the result of 1/a + 1/(a+k) + 1/(a+2k) + ...
 *       for all fractions with denominator smaller than or equal to b.
 * @see {@link https://jutge.org/problems/P76024_en}
 */

'use strict';

/**
 * Calculates the sum of fractions with denominators in an arithmetic
 * progression.
 * 
 * Computes: 1/a + 1/(a+k) + 1/(a+2k) + ... + 1/(a+nk) where (a+nk) is the 
 * largest denominator less than or equal to b.
 * 
 * If a > b, the loop terminates immediately and returns 0 (no terms satisfy
 * the denominator ≤ b condition).
 * 
 * @param {number} a - Starting denominator (must be a positive integer)
 * @param {number} b - Upper bound for denominators (must be a positive integer)
 * @param {number} k - Step value for denominator progression (must be a
 *                     positive integer)
 * @returns {number} The sum of reciprocals of all denominators in the
 *                   progression that are ≤ b. Returns 0 if a > b.
 */
function sumOfFractions(a: number, b: number, k: number): number {
  let result: number = 0;
  for (let i = 0; ; i++) {
    const denominator: number = a + i * k;
    if (denominator > b) break;
    result += 1 / denominator;
  }
  return result;
}

/**
 * Sets up and handles reading data from standard input.
 * Reads lines, processes them, and displays results.
 */
function processInputFractions(): void {
  const readline = require('readline');
  const lineReader = readline.createInterface({
    input: process.stdin,
    output: process.stdout,
    terminal: false,
  });
  lineReader.on('line', (line: string) => {
    const numbers: number[] = line.trim().split(' ', 3).map(Number);
    console.log(sumOfFractions(numbers[0], numbers[1], numbers[2]).toFixed(4));
  });
  lineReader.on('close', () => {
    process.exit(0);
  });
}

processInputFractions();
