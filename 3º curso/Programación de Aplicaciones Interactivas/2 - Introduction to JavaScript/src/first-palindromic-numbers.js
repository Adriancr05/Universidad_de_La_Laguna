/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Feb 02 2026
 * @desc First palindromic numbers
 *       The program that prints the i-th prime palindromic number.
 * @see {@link https://jutge.org/problems/P12848_en}
 */

'use strict';

function isPalindrome(number) {
  let stringNumber = String(number);
  return stringNumber === stringNumber.split('').reverse().join('');
}

function isPrime(number) {
  if (number < 2) return false;
  for (let i = 2; i < Math.sqrt(number); i++) {
    if (number % i === 0) return false;
  }
  return true;
}

function iThPalindromicNumber(number) {
  let result, i = 2;
  while (number) {
    if (isPalindrome(i) && isPrime(i)) {
      number--;
      result = i;
    }
    i++;
  }
  return result
}

function processInput() {
  const readline = require('readline');
  const lineReader = readline.createInterface({
    input: process.stdin,
    output: process.stdout,
    terminal: false,
  });
  lineReader.on('line', (line) => {
    const number = line.trim();
    console.log(iThPalindromicNumber(number));
  });
  lineReader.on('close', () => {
    process.exit(0);
  });
}

processInput();
