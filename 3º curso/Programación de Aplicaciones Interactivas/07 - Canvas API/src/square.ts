/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Mar 17 2026
 * @desc Square
 */

'use strict';

import { Rectangle } from './rectangle.js';
// import { Rectangle } from './rectangle'; - Jest testing

/**
 * Represents a square, a special case of Rectangle where width equals height.
 */
export class Square extends Rectangle {
  /**
   * Creates a new Square instance.
   * @param {CanvasRenderingContext2D} context - The 2D rendering context of the shared canvas.
   * @param {number} canvasWidth - The width of the canvas in pixels.
   * @param {number} canvasHeight - The height of the canvas in pixels.
   * @param {number} xPosition - Optional x-coordinate. Randomly generated if omitted.
   * @param {number} yPosition - Optional y-coordinate. Randomly generated if omitted.
   * @param {string} color - Optional CSS color string. Randomly generated if omitted.
   * @param {number} side - Optional side length in pixels. Randomly generated if omitted.
   * @throws {Error} - If side is provided but not positive.
   */
  constructor(
    context: CanvasRenderingContext2D,
    canvasWidth: number,
    canvasHeight: number,
    xPosition?: number,
    yPosition?: number,
    color?: string,
    side?: number
  ) {
    if (side !== undefined && side <= 0) throw new Error('The side of a square must be positive');
    if (side === undefined) side = Math.floor(Math.random() * Math.min(canvasWidth, canvasHeight)) + 1;
    super(context, canvasWidth, canvasHeight, xPosition, yPosition, color, side, side);
  }
}