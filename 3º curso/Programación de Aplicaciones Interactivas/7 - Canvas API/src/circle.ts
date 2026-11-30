/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Mar 17 2026
 * @desc Circle
 */

'use strict';

import { Shape } from './shape.js';
// import { Shape } from './shape'; - Jest testing

/**
 * Represents a circle that can be drawn on an HTML canvas.
 */
export class Circle extends Shape {
  private radius: number;

  /**
   * Creates a new Circle instance.
   * @param {CanvasRenderingContext2D} context - The 2D rendering context of the shared canvas.
   * @param {number} canvasWidth - The width of the canvas in pixels.
   * @param {number} canvasHeight - The height of the canvas in pixels.
   * @param {number} xPosition - Optional x-coordinate of the center. Randomly generated if omitted.
   * @param {number} yPosition - Optional y-coordinate of the center. Randomly generated if omitted.
   * @param {string} color - Optional CSS color string. Randomly generated if omitted.
   * @param {number} radius - Optional radius in pixels.
   * @throws {Error} - If radius is provided but not positive.
   */
  constructor(
    context: CanvasRenderingContext2D,
    canvasWidth: number,
    canvasHeight: number,
    xPosition?: number,
    yPosition?: number,
    color?: string,
    radius?: number
  ) {
    if (radius !== undefined && radius <= 0) throw new Error('The radius of a circle must be positive');
    super(context, canvasWidth, canvasHeight, xPosition, yPosition, color);
    const maxRadius = Math.floor(Math.min(canvasWidth, canvasHeight) / 2);
    this.radius = radius !== undefined ? radius : this.generateRandom(1, maxRadius);
  }

  /**
   * Draws the circle onto the canvas using the context
   */
  override draw(): void {
    this.context.save();
    this.context.beginPath();
    this.context.arc(this.xPosition, this.yPosition, this.radius, 0, 2 * Math.PI);
    this.context.fillStyle = this.color;
    this.context.fill();
    this.context.restore();
  }
}