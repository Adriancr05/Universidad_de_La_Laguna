/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Feb 02 2026
 * @desc Triangle
 *       Given a number n, the program prints a “triangle of size n”.
 * @see {@link https://jutge.org/problems/P29973}
 */

'use strict';

function triangle(size) {
  for (let i = 0; i < size; i++) {
    let stars = '';
    for (let j = 0; j <= i; j++) {
      stars += '*';
    }
    console.log(stars)
  }
}

function processInput() {
  const readline = require('readline');

  const lineReader = readline.createInterface({
    input: process.stdin,
    output: process.stdout,
    terminal: false,
  });

  lineReader.on('line', (line) => {
    const size = line.trim();
    triangle(+size);
  });

  lineReader.on('close', () => {
    process.exit(0);
  });
}

processInput();
