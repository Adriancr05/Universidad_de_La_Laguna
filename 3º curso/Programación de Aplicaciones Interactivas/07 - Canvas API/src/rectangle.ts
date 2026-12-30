/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Mar 17 2026
 * @desc Rectangle
 */

'use strict';

import { Shape } from './shape.js';
// import { Shape } from './shape'; - Jest testing
/**
 * Represents a rectangle that can be drawn on an HTML canvas.
 */
export class Rectangle extends Shape {
  protected width: number;
  protected height: number;

  /**
   * Creates a new Rectangle instance.
   * @param {CanvasRenderingContext2D} context - The 2D rendering context of the shared canvas.
   * @param {number} canvasWidth - The width of the canvas in pixels.
   * @param {number} canvasHeight - The height of the canvas in pixels.
   * @param {number} xPosition - Optional x-coordinate of the top-left corner. Randomly generated if omitted.
   * @param {number} yPosition - Optional y-coordinate of the top-left corner. Randomly generated if omitted.
   * @param {string} color - Optional CSS color string. Randomly generated if omitted.
   * @param {number} width - Optional width in pixels. Randomly generated if omitted.
   * @param {number} height - Optional height in pixels. Randomly generated if omitted.
   * @throws {Error} - If width or height are provided but not positive.
   */
  constructor(
    context: CanvasRenderingContext2D,
    canvasWidth: number,
    canvasHeight: number,
    xPosition?: number,
    yPosition?: number,
    color?: string,
    width?: number,
    height?: number
  ) {
    if (height !== undefined && height <= 0) throw new Error('A rectangle must have a height');
    if (width !== undefined && width <= 0) throw new Error('A rectangle must have a width');
    super(context, canvasWidth, canvasHeight, xPosition, yPosition, color);
    this.width = width !== undefined ? width : this.generateRandom(1, canvasWidth);
    this.height = height !== undefined ? height : this.generateRandom(1, canvasHeight);
  }

  /**
   * Draws the rectangle onto the canvas.
   */
  override draw(): void {
    this.context.save();
    this.context.fillStyle = this.color;
    this.context.fillRect(this.xPosition, this.yPosition, this.width, this.height);
    this.context.restore();
  }
}