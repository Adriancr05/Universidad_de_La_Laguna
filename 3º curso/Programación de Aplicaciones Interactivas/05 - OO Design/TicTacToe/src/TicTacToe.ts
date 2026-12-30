/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Mar 10 2026
 * @desc Tic Tac Toe
 *       Represents a Tic-Tac-Toe game
 *       Manages the board, moves, and game logic
 */

'use strict';

/**
 * Represents a Tic-Tac-Toe game
 * Manages the board, moves, and game logic
 */
export class TicTacToe {
  private board: string[] = ['·', '·', '·', '·', '·', '·', '·', '·', '·'];

  /**
   * Creates a new game instance with an empty board
   */
  constructor() {}

  /**
   * Checks if the provided coordinates are within the board
   * @param {number} row - Row number (1-3)
   * @param {number} column - Column number (1-3)
   * @returns {boolean} - true if coordinates are valid, false otherwise
   */
  isValid(row: number, column: number): boolean {
    return row >= 1 && row <= 3 && column >= 1 && column <= 3;
  }

  /**
   * Gets the player at a specific board position
   * @param {number} row - Row number (1-3)
   * @param {number} column - Column number (1-3)
   * @returns {string} - 'X', 'O', or '·' (empty)
   */
  playerAt(row: number, column: number): string {
    return this.board[(row - 1) * 3 + column - 1];
  }

  /**
   * Makes a move on the board
   * @param {string} player - Player making the move ('X' or 'O')
   * @param {number} row - Row number (1-3)
   * @param {number} column - Column number (1-3)
   */
  playMove(player: string, row: number, column: number): void {
    this.board[(row - 1) * 3 + column - 1] = player === 'X' ? 'X' : 'O';
  }

  /**
   * Checks if the board is completely full
   * @returns {boolean} - true if there are no empty cells, false otherwise
   */
  isFull(): boolean {
    return !this.board.includes('·');
  }

  /**
   * Generates a string representation of the current board
   * @returns {string} - String with the board formatted in 3 lines
   */
  displayBoard(): string {
    return this.board[0] + ' ' + this.board[1] + ' ' + this.board[2] + '\n' +
           this.board[3] + ' ' + this.board[4] + ' ' + this.board[5] + '\n' +
           this.board[6] + ' ' + this.board[7] + ' ' + this.board[8];
  }

  /**
   * Checks if there's a winner or if the game ended in a tie
   * @returns {string} - The winning player's symbol or 'cat' if it's a tie
   */
  private checkWinner(): string {
    if (this.board[0] === this.board[1] && this.board[0] === this.board[2] && this.board[2] !== '·') return this.board[0];
    if (this.board[0] === this.board[4] && this.board[0] === this.board[8] && this.board[8] !== '·') return this.board[0];
    if (this.board[0] === this.board[3] && this.board[0] === this.board[6] && this.board[6] !== '·') return this.board[0];
    if (this.board[1] === this.board[4] && this.board[1] === this.board[7] && this.board[7] !== '·') return this.board[1];
    if (this.board[2] === this.board[4] && this.board[2] === this.board[6] && this.board[6] !== '·') return this.board[2];
    if (this.board[2] === this.board[5] && this.board[2] === this.board[8] && this.board[8] !== '·') return this.board[2];
    if (this.board[3] === this.board[4] && this.board[3] === this.board[5] && this.board[5] !== '·') return this.board[3];
    if (this.board[6] === this.board[7] && this.board[6] === this.board[8] && this.board[8] !== '·') return this.board[6];
    return 'cat';
  }

  /**
   * Checks if a specific player has won
   * @param {string} player - Player to check ('X' or 'O')
   * @returns {boolean} - true if the player has won, false otherwise
   */
  isWinner(player: string): boolean {
    return this.checkWinner() === player;
  }

  /**
   * Checks if the game ended in a tie (board full with no winner)
   * @returns {boolean} -  true if it's a tie, false otherwise
   */
  isCat(): boolean {
    if (!this.isFull()) return false;
    return this.checkWinner() === 'cat';
  }
}