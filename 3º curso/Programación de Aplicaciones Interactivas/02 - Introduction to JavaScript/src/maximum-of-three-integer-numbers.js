/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Feb 02 2026
 * @desc Maximum of three integer numbers
 *       The program reads three numbers and prints their maximum.
 * @see {@link https://jutge.org/problems/P90615}
 */

'use strict';

function max(firstNumber, secondNumber, thirdNumber) {
  let temp = firstNumber > secondNumber ? firstNumber : secondNumber;
  temp = temp > thirdNumber ? temp : thirdNumber;
  return temp;
}

function processInput() {
  const readline = require('readline');

  const lineReader = readline.createInterface({
    input: process.stdin,
    output: process.stdout,
    terminal: false,
  });

  lineReader.on('line', (line) => {
    const numbers = line.trim().split(' ', 3);
    console.log(max(+numbers[0], +numbers[1], +numbers[2]));
  });

  lineReader.on('close', () => {
    process.exit(0);
  });
}

processInput();
