/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Feb 02 2026
 * @desc Elements
 *       The program is a copy of rock, paper, scissors.
 * @see {@link https://jutge.org/problems/P51352}
 */

'use strict';

function gameResult(firstElement, secondElement) {
  if (firstElement === secondElement) return '-';
  if (firstElement === 'A') {
    if (secondElement === 'P') return '1';
    if (secondElement === 'V') return '2';
  } else if (firstElement === 'P') {
    if (secondElement === 'V') return '1';
    if (secondElement === 'A') return '2';
  } else if (firstElement === 'V') {
    if (secondElement === 'A') return '1';
    if (secondElement === 'P') return '2';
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
    const elements = line.trim().split(' ', 2);
    console.log(gameResult(elements[0], elements[1]));
  });

  lineReader.on('close', () => {
    process.exit(0);
  });
}

processInput();
