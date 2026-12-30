/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Mar 17 2026
 * @desc Tests for Rectangle class
 */

import { describe, it, expect, beforeEach, jest } from '@jest/globals';
import { Rectangle } from '../rectangle';

const mockContext = (): CanvasRenderingContext2D => ({
  save: jest.fn(),
  restore: jest.fn(),
  fillRect: jest.fn(),
  fillStyle: '',
} as unknown as CanvasRenderingContext2D);

const W = 800;
const H = 600;

describe('Rectangle', () => {
  let ctx: CanvasRenderingContext2D;

  beforeEach(() => {
    ctx = mockContext();
  });

  it('creates instance with explicit values', () => {
    const rect = new Rectangle(ctx, W, H, 10, 20, 'red', 100, 50);
    expect(rect).toBeInstanceOf(Rectangle);
  });

  it('creates instance with random values when none are provided', () => {
    const rect = new Rectangle(ctx, W, H);
    expect(rect).toBeInstanceOf(Rectangle);
  });

  it('throws if width is zero', () => {
    expect(() => new Rectangle(ctx, W, H, 0, 0, 'red', 0, 50))
      .toThrow('A rectangle must have a width');
  });

  it('throws if width is negative', () => {
    expect(() => new Rectangle(ctx, W, H, 0, 0, 'red', -1, 50))
      .toThrow('A rectangle must have a width');
  });

  it('throws if height is zero', () => {
    expect(() => new Rectangle(ctx, W, H, 0, 0, 'red', 100, 0))
      .toThrow('A rectangle must have a height');
  });

  it('throws if height is negative', () => {
    expect(() => new Rectangle(ctx, W, H, 0, 0, 'red', 100, -5))
      .toThrow('A rectangle must have a height');
  });

  it('throws if x-coordinate is negative', () => {
    expect(() => new Rectangle(ctx, W, H, -1, 0))
      .toThrow('The coordinates must be positive');
  });

  it('throws if y-coordinate is negative', () => {
    expect(() => new Rectangle(ctx, W, H, 0, -1))
      .toThrow('The coordinates must be positive');
  });

  it('draw calls context.save and context.restore', () => {
    const rect = new Rectangle(ctx, W, H, 10, 20, 'red', 100, 50);
    rect.draw();
    expect(ctx.save).toHaveBeenCalledTimes(1);
    expect(ctx.restore).toHaveBeenCalledTimes(1);
  });

  it('draw calls context.fillRect with correct arguments', () => {
    const rect = new Rectangle(ctx, W, H, 10, 20, 'red', 100, 50);
    rect.draw();
    expect(ctx.fillRect).toHaveBeenCalledWith(10, 20, 100, 50);
  });

  it('draw sets fillStyle to the provided color', () => {
    const rect = new Rectangle(ctx, W, H, 10, 20, 'blue', 100, 50);
    rect.draw();
    expect(ctx.fillStyle).toBe('blue');
  });
});