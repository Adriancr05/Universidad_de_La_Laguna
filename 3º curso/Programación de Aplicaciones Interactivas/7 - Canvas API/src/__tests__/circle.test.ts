/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Mar 17 2026
 * @desc Tests for Circle class
 */

import { describe, it, expect, beforeEach, jest } from '@jest/globals';
import { Circle } from '../circle';

const mockContext = (): CanvasRenderingContext2D => ({
  save: jest.fn(),
  restore: jest.fn(),
  beginPath: jest.fn(),
  arc: jest.fn(),
  fill: jest.fn(),
  fillStyle: '',
} as unknown as CanvasRenderingContext2D);

const W = 800;
const H = 600;

describe('Circle', () => {
  let ctx: CanvasRenderingContext2D;

  beforeEach(() => {
    ctx = mockContext();
  });

  it('creates instance with explicit values', () => {
    const circle = new Circle(ctx, W, H, 100, 100, 'purple', 50);
    expect(circle).toBeInstanceOf(Circle);
  });

  it('creates instance with random values when none are provided', () => {
    const circle = new Circle(ctx, W, H);
    expect(circle).toBeInstanceOf(Circle);
  });

  it('throws if radius is zero', () => {
    expect(() => new Circle(ctx, W, H, 0, 0, 'red', 0))
      .toThrow('The radius of a circle must be positive');
  });

  it('throws if radius is negative', () => {
    expect(() => new Circle(ctx, W, H, 0, 0, 'red', -5))
      .toThrow('The radius of a circle must be positive');
  });

  it('throws if x-coordinate is negative', () => {
    expect(() => new Circle(ctx, W, H, -1, 0))
      .toThrow('The coordinates must be positive');
  });

  it('throws if y-coordinate is negative', () => {
    expect(() => new Circle(ctx, W, H, 0, -1))
      .toThrow('The coordinates must be positive');
  });

  it('draw calls context.save and context.restore', () => {
    const circle = new Circle(ctx, W, H, 100, 100, 'purple', 50);
    circle.draw();
    expect(ctx.save).toHaveBeenCalledTimes(1);
    expect(ctx.restore).toHaveBeenCalledTimes(1);
  });

  it('draw calls arc with correct arguments', () => {
    const circle = new Circle(ctx, W, H, 100, 100, 'purple', 50);
    circle.draw();
    expect(ctx.arc).toHaveBeenCalledWith(100, 100, 50, 0, 2 * Math.PI);
  });

  it('draw calls beginPath and fill', () => {
    const circle = new Circle(ctx, W, H, 100, 100, 'purple', 50);
    circle.draw();
    expect(ctx.beginPath).toHaveBeenCalledTimes(1);
    expect(ctx.fill).toHaveBeenCalledTimes(1);
  });

  it('draw sets fillStyle to the provided color', () => {
    const circle = new Circle(ctx, W, H, 100, 100, 'purple', 50);
    circle.draw();
    expect(ctx.fillStyle).toBe('purple');
  });
});