/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Mar 10 2026
 * @desc Main Tic Tac Toe
 */

'use strict';

import * as readline from 'readline';
import { TicTacToe } from './TicTacToe';

/**
 * Reads an integer from standard input
 * @returns {Promise<number>} - The number entered by the user
 */
function readInt(): Promise<number> {
  const rl = readline.createInterface({
    input: process.stdin,
    output: process.stdout
  });
  return new Promise<number>((resolve) => {
    rl.question('Insert number: ', (answer) => {
      rl.close();
      resolve(parseInt(answer, 10));
    });
  });
}

/**
 * Main game function that runs the Tic-Tac-Toe game loop
 * @returns {Promise<void>} - A Promise that resolves when the game ends
 */
export async function main(): Promise<void> { 
  const PLAYER_X: string = 'X';
  const PLAYER_O: string = 'O';
  const EMPTY_SQUARE: string = '·';
  let player: string = PLAYER_X;
  let ticTacToe = new TicTacToe();
  while (!(ticTacToe.isWinner(PLAYER_X) || ticTacToe.isWinner(PLAYER_O) || ticTacToe.isFull())) {
    ticTacToe.displayBoard();
    console.log(player + ', choose your location (row, column): ');
    let row: number;
    row = await readInt();
    let column: number;
    column = await readInt();
    while (!ticTacToe.isValid(row, column) || ticTacToe.playerAt(row, column) != EMPTY_SQUARE) {
      if (!ticTacToe.isValid(row, column)) {
        console.log('That is not a valid location. Try again.');
      } else if (ticTacToe.playerAt(row, column) != EMPTY_SQUARE) {
        console.log('That location is already full. Try again.');
      }
      console.log('Choose your location (row, column): ');
      row = await readInt();
      column = await readInt();
    }
    ticTacToe.playMove(player, row, column);
    console.log(ticTacToe.displayBoard());
    if (player === PLAYER_X) player = PLAYER_O;
    else player = PLAYER_X;
  }
  if (ticTacToe.isWinner(PLAYER_X)) console.log('X is the winner!');
  if (ticTacToe.isWinner(PLAYER_O)) console.log('O is the winner!');
  if (ticTacToe.isCat()) console.log('The game is a tie.');
}

main();