/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Mar 10 2026
 * @desc Chess Board
 *       Main program that uses the ChessBoard class to solve
 *       the N-Queens Problem 
 */

import { ChessBoard } from './ChessBoard'

function main(): void {
  const fs: any = require('fs');
  const size: number = Number(fs.readFileSync(0, 'utf8').trim());
  const solver = new ChessBoard(size);
  console.log(solver.countSolutions());
}

main();