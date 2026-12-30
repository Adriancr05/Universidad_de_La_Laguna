/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Mar 17 2026
 * @desc Triangle
 */

'use strict';

import { Shape } from './shape.js';
// import { Shape } from './shape'; - Jest testing

/**
 * Represents an isosceles triangle drawn on an HTML canvas.
 */
export class Triangle extends Shape {
  private width: number;
  private height: number;

  /**
   * Creates a new Triangle instance.
   * @param {CanvasRenderingContext2D} context - The 2D rendering context of the shared canvas.
   * @param {number} canvasWidth - The width of the canvas in pixels.
   * @param {number} canvasHeight - The height of the canvas in pixels.
   * @param {number} xPosition - Optional x-coordinate of the bottom-left vertex. Randomly generated if omitted.
   * @param {number} yPosition - Optional y-coordinate of the apex. Randomly generated if omitted.
   * @param {string} color - Optional CSS color string. Randomly generated if omitted.
   * @param {number} width - Optional base width in pixels. Randomly generated if omitted.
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
    if (height !== undefined && height <= 0) throw new Error('A triangle must have a height');
    if (width !== undefined && width <= 0) throw new Error('A triangle must have a width');
    super(context, canvasWidth, canvasHeight, xPosition, yPosition, color);
    this.width = width !== undefined ? width : this.generateRandom(1, canvasWidth);
    this.height = height !== undefined ? height : this.generateRandom(1, canvasHeight);
  }

  /**
   * Draws the triangle onto the canvas using a filled path.
   */
  override draw(): void {
    this.context.save();
    this.context.beginPath();
    this.context.moveTo(this.xPosition, this.yPosition + this.height);
    this.context.lineTo(this.xPosition + this.width / 2, this.yPosition);
    this.context.lineTo(this.xPosition + this.width, this.yPosition + this.height);
    this.context.fillStyle = this.color;
    this.context.fill();
    this.context.restore();
  }
}