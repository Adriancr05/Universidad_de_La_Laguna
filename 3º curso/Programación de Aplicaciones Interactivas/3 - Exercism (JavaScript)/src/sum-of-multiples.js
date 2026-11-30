/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Feb 10 2026
 * @desc Sum of Multiples
 */

'use strict';

export const sum = (magicalItems, level) => {
  let sum = 0;
  let multiples = [];
  for (let item of magicalItems) {
    if (item) {
      for (let i = item; i < level; i += item) {
        if (multiples.find((num) => num == i) === undefined) {
          multiples.push(i);
          sum += i;
        }
      }
    }
  }
  return sum;
};