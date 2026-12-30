/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Mar 10 2026
 * @desc Chess Board
 *       Represents a chess board solver for the N-Queens problem.
 *       This class implements an algorithm to count the number of valid queen
 *       placements on an n×n chess board where no two queens threaten each other.
 */

'use strict';

const NORMAL_CHESS_BOARD_SIZE: number = 8;

/**
 * Represents a chess board solver for the N-Queens problem.
 * This class implements an algorithm to count the number of valid queen
 * placements on an n×n chess board where no two queens threaten each other.
 */
export class ChessBoard {
  private mask: number;
  private solutions: number = 0;

  /**
   * Creates a new ChessBoard instance.
   * @param {number} size - The dimension of the square board
   */
  constructor(size: number = NORMAL_CHESS_BOARD_SIZE) {
    this.mask = (1 << size) - 1;
  }

  /**
   * Recursive backtracking solver for the N-Queens problem.
   * Uses bit manipulation to track occupied columns and diagonals efficiently.
   * 
   * @param {number} cols - Bit mask representing columns already occupied by queens
   * @param {number} diag1 - Bit mask representing diagonals occupied by queens
   * @param {number} diag2 - Bit mask representing diagonals occupied by queens
   */
  private solve(cols: number, diag1: number, diag2: number): void {
    if (cols === this.mask) {
      this.solutions++;
      return;
    }
    let available = ~(cols | diag1 | diag2) & this.mask;
    while (available) {
      const bit = available & -available;
      available -= bit;
      this.solve(cols | bit, (diag1 | bit) << 1, (diag2 | bit) >> 1);
    }
  }

  /**
   * Counts the total number of valid N-Queens solutions for the current board size.
   * Resets the solution counter and initiates the backtracking algorithm.
   * @returns {number} - The number of valid queen placements on the board
   */
  countSolutions(): number {
    this.solutions = 0;
    this.solve(0, 0, 0);
    return this.solutions;
  }
}
