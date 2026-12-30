/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Feb 24 2026
 * @desc The most frequent element
 *       Given two sequences of numbers, each sorted nondecreasingly,
 *       the program computes which number occurs more times in total
 *       in both sequences, and how many times it occurs.
 * @see {@link https://jutge.org/problems/P66257_en}
 */

'use strict';

import * as fs from "fs";

function countElements(firstSequence: number[], secondSequence: number[]): string {
  return '';
}

function processInput():void {
  const input = fs.readFileSync(0, "utf8").trim().split(/\s+/).map(Number);
  let index = 0;
  const temp1 = input[index++];
  const firstSequence = input.slice(index, index + temp1);
  index += temp1;
  const temp2 = input[index++];
  const secondSequence = input.slice(index, index + temp2);
  index += temp2;
  console.log(countElements(firstSequence, secondSequence));
}

processInput();