/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Mar 17 2026
 * @desc Tests for Triangle class
 */

import { describe, it, expect, beforeEach, jest } from '@jest/globals';
import { Triangle } from '../triangle';

const mockContext = (): CanvasRenderingContext2D => ({
  save: jest.fn(),
  restore: jest.fn(),
  beginPath: jest.fn(),
  moveTo: jest.fn(),
  lineTo: jest.fn(),
  fill: jest.fn(),
  fillStyle: '',
} as unknown as CanvasRenderingContext2D);

const W = 800;
const H = 600;

describe('Triangle', () => {
  let ctx: CanvasRenderingContext2D;

  beforeEach(() => {
    ctx = mockContext();
  });

  it('creates instance with explicit values', () => {
    const tri = new Triangle(ctx, W, H, 10, 10, 'orange', 120, 80);
    expect(tri).toBeInstanceOf(Triangle);
  });

  it('creates instance with random values when none are provided', () => {
    const tri = new Triangle(ctx, W, H);
    expect(tri).toBeInstanceOf(Triangle);
  });

  it('throws if width is zero', () => {
    expect(() => new Triangle(ctx, W, H, 0, 0, 'red', 0, 50))
      .toThrow('A triangle must have a width');
  });

  it('throws if width is negative', () => {
    expect(() => new Triangle(ctx, W, H, 0, 0, 'red', -10, 50))
      .toThrow('A triangle must have a width');
  });

  it('throws if height is zero', () => {
    expect(() => new Triangle(ctx, W, H, 0, 0, 'red', 100, 0))
      .toThrow('A triangle must have a height');
  });

  it('throws if height is negative', () => {
    expect(() => new Triangle(ctx, W, H, 0, 0, 'red', 100, -1))
      .toThrow('A triangle must have a height');
  });

  it('draw calls context.save and context.restore', () => {
    const tri = new Triangle(ctx, W, H, 10, 10, 'orange', 120, 80);
    tri.draw();
    expect(ctx.save).toHaveBeenCalledTimes(1);
    expect(ctx.restore).toHaveBeenCalledTimes(1);
  });

  it('draw calls beginPath, moveTo, lineTo twice and fill', () => {
    const tri = new Triangle(ctx, W, H, 10, 10, 'orange', 120, 80);
    tri.draw();
    expect(ctx.beginPath).toHaveBeenCalledTimes(1);
    expect(ctx.moveTo).toHaveBeenCalledTimes(1);
    expect(ctx.lineTo).toHaveBeenCalledTimes(2);
    expect(ctx.fill).toHaveBeenCalledTimes(1);
  });

  it('draw uses correct vertex coordinates', () => {
    // x=10, y=10, width=120, height=80
    // bottom-left: (10, 90)  apex: (70, 10)  bottom-right: (130, 90)
    const tri = new Triangle(ctx, W, H, 10, 10, 'orange', 120, 80);
    tri.draw();
    expect(ctx.moveTo).toHaveBeenCalledWith(10, 90);
    expect(ctx.lineTo).toHaveBeenCalledWith(70, 10);
    expect(ctx.lineTo).toHaveBeenCalledWith(130, 90);
  });
});