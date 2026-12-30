/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Feb 10 2026
 * @desc Is it a palindrome?
 *       The function tells if a string is a palindrome or not
 * @see {@link https://jutge.org/problems/P50497_en}
 */

'use strict';

function isPalindrome(s) {
  const cleanText = s.toLowerCase().replace(' ', '');
  const reversedText = cleanText.split('').reverse().join('');
  return cleanText === reversedText;
}
