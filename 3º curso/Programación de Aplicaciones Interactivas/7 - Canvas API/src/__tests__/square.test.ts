/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Mar 17 2026
 * @desc Tests for Square class
 */

import { describe, it, expect, beforeEach, jest } from '@jest/globals';
import { Rectangle } from '../rectangle';
import { Square } from '../square';

const mockContext = (): CanvasRenderingContext2D => ({
  save: jest.fn(),
  restore: jest.fn(),
  fillRect: jest.fn(),
  fillStyle: '',
} as unknown as CanvasRenderingContext2D);

const W = 800;
const H = 600;

describe('Square', () => {
  let ctx: CanvasRenderingContext2D;

  beforeEach(() => {
    ctx = mockContext();
  });

  it('creates instance with explicit side', () => {
    const sq = new Square(ctx, W, H, 10, 10, 'green', 80);
    expect(sq).toBeInstanceOf(Square);
  });

  it('creates instance with random side when omitted', () => {
    const sq = new Square(ctx, W, H);
    expect(sq).toBeInstanceOf(Square);
  });

  it('throws if side is zero', () => {
    expect(() => new Square(ctx, W, H, 0, 0, 'red', 0))
      .toThrow('The side of a square must be positive');
  });

  it('throws if side is negative', () => {
    expect(() => new Square(ctx, W, H, 0, 0, 'red', -10))
      .toThrow('The side of a square must be positive');
  });

  it('is an instance of Rectangle', () => {
    const sq = new Square(ctx, W, H, 0, 0, 'red', 50);
    expect(sq).toBeInstanceOf(Rectangle);
  });

  it('draw calls context.save and context.restore', () => {
    const sq = new Square(ctx, W, H, 5, 5, 'red', 60);
    sq.draw();
    expect(ctx.save).toHaveBeenCalledTimes(1);
    expect(ctx.restore).toHaveBeenCalledTimes(1);
  });

  it('draw calls fillRect with equal width and height (side × side)', () => {
    const sq = new Square(ctx, W, H, 5, 5, 'red', 60);
    sq.draw();
    expect(ctx.fillRect).toHaveBeenCalledWith(5, 5, 60, 60);
  });
});