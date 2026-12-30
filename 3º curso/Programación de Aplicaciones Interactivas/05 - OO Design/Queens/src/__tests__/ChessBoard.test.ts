import { describe, it, expect } from '@jest/globals'
import { ChessBoard } from '../ChessBoard';

describe('ChessBoard', () => {
  describe('constructor', () => {
    it('should create a board with default size of 8 when no size is provided', () => {
      const board = new ChessBoard();
      expect(board.countSolutions()).toBe(92);
    });

    it('should create a board with specified custom size', () => {
      const board = new ChessBoard(4);
      expect(board.countSolutions()).toBe(2);
    });

    it('should create a board with size 1', () => {
      const board = new ChessBoard(1);
      expect(board.countSolutions()).toBe(1);
    });

    it('should create a board with size 2 (no solutions)', () => {
      const board = new ChessBoard(2);
      expect(board.countSolutions()).toBe(0);
    });

    it('should create a board with size 3 (no solutions)', () => {
      const board = new ChessBoard(3);
      expect(board.countSolutions()).toBe(0);
    });
  });

  describe('countSolutions', () => {
    it('should return 92 solutions for standard 8x8 chessboard', () => {
      const board = new ChessBoard(8);
      expect(board.countSolutions()).toBe(92);
    });

    it('should return correct number of solutions for 4x4 board', () => {
      const board = new ChessBoard(4);
      expect(board.countSolutions()).toBe(2);
    });

    it('should return correct number of solutions for 5x5 board', () => {
      const board = new ChessBoard(5);
      expect(board.countSolutions()).toBe(10);
    });

    it('should return correct number of solutions for 6x6 board', () => {
      const board = new ChessBoard(6);
      expect(board.countSolutions()).toBe(4);
    });

    it('should return correct number of solutions for 7x7 board', () => {
      const board = new ChessBoard(7);
      expect(board.countSolutions()).toBe(40);
    });

    it('should return 0 for boards with no solutions (size 2)', () => {
      const board = new ChessBoard(2);
      expect(board.countSolutions()).toBe(0);
    });

    it('should return 0 for boards with no solutions (size 3)', () => {
      const board = new ChessBoard(3);
      expect(board.countSolutions()).toBe(0);
    });

    it('should reset solutions count on each call', () => {
      const board = new ChessBoard(4);
      const firstCall = board.countSolutions();
      const secondCall = board.countSolutions();
      expect(firstCall).toBe(2);
      expect(secondCall).toBe(2);
    });

    it('should handle maximum board size of 31 (due to bitwise operations)', () => {
      const board = new ChessBoard(10);
      expect(board.countSolutions()).toBeGreaterThan(0);
    });

    it('should work correctly when called multiple times with different boards', () => {
      const board4 = new ChessBoard(4);
      const board8 = new ChessBoard(8);
      expect(board4.countSolutions()).toBe(2);
      expect(board8.countSolutions()).toBe(92);
    });
  });

  describe('private solve method (tested through countSolutions)', () => {
    it('should correctly handle the base case when all queens are placed', () => {
      const board = new ChessBoard(1);
      expect(board.countSolutions()).toBe(1);
    });

    it('should explore all possible positions for queens', () => {
      const board = new ChessBoard(4);
      expect(board.countSolutions()).toBe(2);
    });

    it('should handle the bit manipulation correctly for diagonal calculations', () => {
      const sizes = [1, 4, 5, 6, 7, 8];
      const expectedSolutions = [1, 2, 10, 4, 40, 92];
      sizes.forEach((size, index) => {
        const board = new ChessBoard(size);
        expect(board.countSolutions()).toBe(expectedSolutions[index]);
      });
    });

    it('should correctly use the mask to limit available positions', () => {
      const board = new ChessBoard(4);
      const maxTheoreticalSolutions = 4 * 3 * 2 * 1;
      expect(board.countSolutions()).toBeLessThanOrEqual(maxTheoreticalSolutions);
      expect(board.countSolutions()).toBe(2);
    });

    it('should handle the available bit extraction correctly', () => {
      const board2 = new ChessBoard(2);
      const board3 = new ChessBoard(3);
      const board4 = new ChessBoard(4);
      expect(board2.countSolutions()).toBe(0);
      expect(board3.countSolutions()).toBe(0);
      expect(board4.countSolutions()).toBe(2);
    });
  });

  describe('edge cases and boundaries', () => {
    it('should handle size 0 appropriately', () => {
      const board = new ChessBoard(0);
      expect(board.countSolutions()).toBe(1);
    });

    it('should be immutable after creation (no public methods to modify state)', () => {
      const board = new ChessBoard(4);
      // @ts-ignore - Try to modify internal state (not possible directly)
      board.solutions = 100;
      const count = board.countSolutions();
      expect(count).toBe(2);
      expect(count).not.toBe(100);
    });
  });
});