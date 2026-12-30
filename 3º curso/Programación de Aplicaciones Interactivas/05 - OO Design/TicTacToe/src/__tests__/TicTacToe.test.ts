import { describe, it, expect, beforeEach } from '@jest/globals'
import { TicTacToe } from '../TicTacToe';

describe('TicTacToe', () => {
  let game: TicTacToe;

  beforeEach(() => {
    game = new TicTacToe();
  });

  describe('isValid', () => {
    it('should return true for valid positions', () => {
      expect(game.isValid(1, 1)).toBe(true);
      expect(game.isValid(1, 3)).toBe(true);
      expect(game.isValid(3, 1)).toBe(true);
      expect(game.isValid(3, 3)).toBe(true);
      expect(game.isValid(2, 2)).toBe(true);
    });

    it('should return false for invalid rows', () => {
      expect(game.isValid(0, 1)).toBe(false);
      expect(game.isValid(4, 1)).toBe(false);
      expect(game.isValid(-1, 1)).toBe(false);
    });

    it('should return false for invalid columns', () => {
      expect(game.isValid(1, 0)).toBe(false);
      expect(game.isValid(1, 4)).toBe(false);
      expect(game.isValid(1, -1)).toBe(false);
    });

    it('should return false for both invalid row and column', () => {
      expect(game.isValid(0, 0)).toBe(false);
      expect(game.isValid(4, 4)).toBe(false);
    });
  });

  describe('playerAt', () => {
    it('should return empty dot for unplayed positions', () => {
      expect(game.playerAt(1, 1)).toBe('·');
      expect(game.playerAt(2, 2)).toBe('·');
      expect(game.playerAt(3, 3)).toBe('·');
    });

    it('should return the player after a move', () => {
      game.playMove('X', 1, 1);
      expect(game.playerAt(1, 1)).toBe('X');
      
      game.playMove('O', 2, 2);
      expect(game.playerAt(2, 2)).toBe('O');
    });

    it('should handle multiple moves correctly', () => {
      game.playMove('X', 1, 1);
      game.playMove('O', 1, 2);
      game.playMove('X', 1, 3);
      
      expect(game.playerAt(1, 1)).toBe('X');
      expect(game.playerAt(1, 2)).toBe('O');
      expect(game.playerAt(1, 3)).toBe('X');
    });
  });

  describe('playMove', () => {
    it('should place X correctly', () => {
      game.playMove('X', 1, 1);
      expect(game.playerAt(1, 1)).toBe('X');
    });

    it('should place O correctly', () => {
      game.playMove('O', 2, 2);
      expect(game.playerAt(2, 2)).toBe('O');
    });

    it('should handle uppercase X', () => {
      game.playMove('X', 3, 3);
      expect(game.playerAt(3, 3)).toBe('X');
    });

    it('should handle uppercase O', () => {
      game.playMove('O', 1, 2);
      expect(game.playerAt(1, 2)).toBe('O');
    });

    it('should overwrite existing moves', () => {
      game.playMove('X', 1, 1);
      game.playMove('O', 1, 1);
      expect(game.playerAt(1, 1)).toBe('O');
    });
  });

  describe('isFull', () => {
    it('should return false for empty board', () => {
      expect(game.isFull()).toBe(false);
    });

    it('should return false for partially filled board', () => {
      game.playMove('X', 1, 1);
      game.playMove('O', 2, 2);
      expect(game.isFull()).toBe(false);
    });

    it('should return true for completely filled board', () => {
      const moves = [
        ['X', 1, 1], ['O', 1, 2], ['X', 1, 3],
        ['O', 2, 1], ['X', 2, 2], ['O', 2, 3],
        ['X', 3, 1], ['O', 3, 2], ['X', 3, 3]
      ];
      
      moves.forEach(([player, row, col]) => {
        game.playMove(player as string, row as number, col as number);
      });
      
      expect(game.isFull()).toBe(true);
    });
  });

  describe('displayBoard', () => {
    it('should display empty board correctly', () => {
      const expected = '· · ·\n· · ·\n· · ·';
      expect(game.displayBoard()).toBe(expected);
    });

    it('should display board with moves correctly', () => {
      game.playMove('X', 1, 1);
      game.playMove('O', 2, 2);
      game.playMove('X', 3, 3);
      
      const expected = 'X · ·\n· O ·\n· · X';
      expect(game.displayBoard()).toBe(expected);
    });

    it('should display full board correctly', () => {
      const moves = [
        ['X', 1, 1], ['O', 1, 2], ['X', 1, 3],
        ['O', 2, 1], ['X', 2, 2], ['O', 2, 3],
        ['X', 3, 1], ['O', 3, 2], ['X', 3, 3]
      ];
      
      moves.forEach(([player, row, col]) => {
        game.playMove(player as string, row as number, col as number);
      });
      
      const expected = 'X O X\nO X O\nX O X';
      expect(game.displayBoard()).toBe(expected);
    });
  });

  describe('isWinner', () => {
    describe('X wins', () => {
      it('should detect X winning in top row', () => {
        game.playMove('X', 1, 1);
        game.playMove('X', 1, 2);
        game.playMove('X', 1, 3);
        expect(game.isWinner('X')).toBe(true);
      });

      it('should detect X winning in middle row', () => {
        game.playMove('X', 2, 1);
        game.playMove('X', 2, 2);
        game.playMove('X', 2, 3);
        expect(game.isWinner('X')).toBe(true);
      });

      it('should detect X winning in bottom row', () => {
        game.playMove('X', 3, 1);
        game.playMove('X', 3, 2);
        game.playMove('X', 3, 3);
        expect(game.isWinner('X')).toBe(true);
      });

      it('should detect X winning in left column', () => {
        game.playMove('X', 1, 1);
        game.playMove('X', 2, 1);
        game.playMove('X', 3, 1);
        expect(game.isWinner('X')).toBe(true);
      });

      it('should detect X winning in middle column', () => {
        game.playMove('X', 1, 2);
        game.playMove('X', 2, 2);
        game.playMove('X', 3, 2);
        expect(game.isWinner('X')).toBe(true);
      });

      it('should detect X winning in right column', () => {
        game.playMove('X', 1, 3);
        game.playMove('X', 2, 3);
        game.playMove('X', 3, 3);
        expect(game.isWinner('X')).toBe(true);
      });

      it('should detect X winning in main diagonal', () => {
        game.playMove('X', 1, 1);
        game.playMove('X', 2, 2);
        game.playMove('X', 3, 3);
        expect(game.isWinner('X')).toBe(true);
      });

      it('should detect X winning in anti-diagonal', () => {
        game.playMove('X', 1, 3);
        game.playMove('X', 2, 2);
        game.playMove('X', 3, 1);
        expect(game.isWinner('X')).toBe(true);
      });
    });

    describe('O wins', () => {
      it('should detect O winning in top row', () => {
        game.playMove('O', 1, 1);
        game.playMove('O', 1, 2);
        game.playMove('O', 1, 3);
        expect(game.isWinner('O')).toBe(true);
      });

      it('should detect O winning in middle row', () => {
        game.playMove('O', 2, 1);
        game.playMove('O', 2, 2);
        game.playMove('O', 2, 3);
        expect(game.isWinner('O')).toBe(true);
      });

      it('should detect O winning in bottom row', () => {
        game.playMove('O', 3, 1);
        game.playMove('O', 3, 2);
        game.playMove('O', 3, 3);
        expect(game.isWinner('O')).toBe(true);
      });

      it('should detect O winning in left column', () => {
        game.playMove('O', 1, 1);
        game.playMove('O', 2, 1);
        game.playMove('O', 3, 1);
        expect(game.isWinner('O')).toBe(true);
      });

      it('should detect O winning in anti-diagonal', () => {
        game.playMove('O', 1, 3);
        game.playMove('O', 2, 2);
        game.playMove('O', 3, 1);
        expect(game.isWinner('O')).toBe(true);
      });
    });

    describe('No winner', () => {
      it('should return false when game is in progress', () => {
        game.playMove('X', 1, 1);
        game.playMove('O', 2, 2);
        expect(game.isWinner('X')).toBe(false);
        expect(game.isWinner('O')).toBe(false);
      });

      it('should return false for cat game', () => {
        const moves = [
          ['X', 1, 1], ['O', 1, 2], ['X', 1, 3],
          ['X', 2, 1], ['O', 2, 2], ['X', 2, 3],
          ['O', 3, 1], ['X', 3, 2], ['O', 3, 3]
        ];
        
        moves.forEach(([player, row, col]) => {
          game.playMove(player as string, row as number, col as number);
        });
        
        expect(game.isWinner('X')).toBe(false);
        expect(game.isWinner('O')).toBe(false);
      });
    });
  });

  describe('isCat', () => {
    it('should return false when board is not full', () => {
      game.playMove('X', 1, 1);
      game.playMove('O', 2, 2);
      expect(game.isCat()).toBe(false);
    });

    it('should return false when there is a winner', () => {
      game.playMove('X', 1, 1);
      game.playMove('X', 1, 2);
      game.playMove('X', 1, 3);
      expect(game.isCat()).toBe(false);
    });

    it('should return true for a cat game', () => {
      const moves = [
        ['X', 1, 1], ['O', 1, 2], ['X', 1, 3],
        ['X', 2, 1], ['O', 2, 2], ['X', 2, 3],
        ['O', 3, 1], ['X', 3, 2], ['O', 3, 3]
      ];
      
      moves.forEach(([player, row, col]) => {
        game.playMove(player as string, row as number, col as number);
      });
      
      expect(game.isCat()).toBe(true);
    });

    it('should return false for a full board with a winner', () => {
      const moves = [
        ['X', 1, 1], ['O', 1, 2], ['X', 1, 3],
        ['X', 2, 1], ['O', 2, 2], ['X', 2, 3],
        ['O', 3, 1], ['X', 3, 2], ['X', 3, 3]
      ];
      
      moves.forEach(([player, row, col]) => {
        game.playMove(player as string, row as number, col as number);
      });
      
      expect(game.isCat()).toBe(false);
    });
  });
});