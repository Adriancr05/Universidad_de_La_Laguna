/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Mar 17 2026
 * @desc Shape
 */

'use strict';

/**
 * Abstract base class representing a generic drawable shape on an HTML canvas.
 */
export abstract class Shape {
  protected xPosition: number;
  protected yPosition: number;
  protected color: string;

  /**
   * Creates a new Shape instance.
   * @param {CanvasRenderingContext2D} context - The 2D rendering context of the shared canvas.
   * @param {number} canvasWidth - The width of the canvas in pixels.
   * @param {number} canvasHeight - The height of the canvas in pixels.
   * @param {number} xPosition - Optional x-coordinate. Randomly generated if omitted.
   * @param {number} yPosition - Optional y-coordinate. Randomly generated if omitted.
   * @param {number} color - Optional CSS color string. Randomly generated if omitted.
   * @throws {Error} - If either coordinate is negative.
   */
  constructor(
    protected readonly context: CanvasRenderingContext2D,
    protected readonly canvasWidth: number,
    protected readonly canvasHeight: number,
    xPosition?: number,
    yPosition?: number,
    color?: string
  ) {
    if (xPosition !== undefined && xPosition < 0 || yPosition !== undefined && yPosition < 0) {
      throw new Error('The coordinates must be positive');
    }
    this.xPosition = xPosition !== undefined ? xPosition : this.generateRandom(0, canvasWidth);
    this.yPosition = yPosition !== undefined ? yPosition : this.generateRandom(0, canvasHeight);
    if (color !== undefined) {
      this.color = color;
    } else {
      const red: number = this.generateRandom(0, 255);
      const green: number = this.generateRandom(0, 255);
      const blue: number = this.generateRandom(0, 255);
      const alpha = Math.random().toFixed(2);
      this.color = `rgba(${red}, ${green}, ${blue}, ${alpha})`;
    }
  }

  /**
   * Generates a random integer between `min` and `max` (both inclusive).
   * @param {number} min - The minimum value.
   * @param {number} max - The maximum value.
   * @returns {number} - A random integer in the range [min, max].
   */
  protected generateRandom(min: number, max: number): number {
    min = Math.ceil(min);
    max = Math.floor(max);
    return Math.floor(Math.random() * (max - min + 1)) + min;
  }

  /**
   * Draws the shape onto the canvas using the stored rendering context.
   */
  abstract draw(): void;
}