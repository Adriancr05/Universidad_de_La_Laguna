/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Apr 7 2026
 * @desc Viewport
 */

/** @desc Represents a point in 2-D canvas pixel space */
export interface Point {
  px: number;  // Horizontal pixel position
  py: number;  // Vertical pixel position
}

/** @desc Encapsulates the mathematical coordinate window */
export class Viewport {
  /**
   * @desc Creates a new viewport
   * @param xMin - Left boundary of the mathematical x-axis
   * @param xMax - Right boundary of the mathematical x-axis
   * @param yMin - Bottom boundary of the mathematical y-axis
   * @param yMax - Top boundary of the mathematical y-axis
   */
  constructor(
    private xMin: number,
    private xMax: number,
    private yMin: number,
    private yMax: number
  ) {}

  /** @desc Returns the left x boundary */
  getXMin(): number { return this.xMin; }
  /** @desc Returns the right x boundary */
  getXMax(): number { return this.xMax; }
  /** @desc Returns the bottom y boundary */
  getYMin(): number { return this.yMin; }
  /** @desc Returns the top y boundary */
  getYMax(): number { return this.yMax; }

  /** @desc Sets the left x boundary. @param value - New value. */
  setXMin(value: number): void { this.xMin = value; }
  /** @desc Sets the right x boundary. @param value - New value. */
  setXMax(value: number): void { this.xMax = value; }
  /** @desc Sets the bottom y boundary. @param value - New value. */
  setYMin(value: number): void { this.yMin = value; }
  /** @desc ets the top y boundary. @param value - New value. */
  setYMax(value: number): void { this.yMax = value; }

  /**
   * @desc Converts a mathematical (world) coordinate pair to canvas pixel coordinates
   * @param worldX       - The mathematical x coordinate
   * @param worldY       - The mathematical y coordinate
   * @param canvasWidth  - The width of the target canvas in pixels
   * @param canvasHeight - The height of the target canvas in pixels
   * @returns {Point}    - A pointwith the corresponding pixel coordinates
   */
  toCanvas(worldX: number, worldY: number, canvasWidth: number, canvasHeight: number): Point {
    const px = ((worldX - this.xMin) / (this.xMax - this.xMin)) * canvasWidth;
    const py = canvasHeight - ((worldY - this.yMin) / (this.yMax - this.yMin)) * canvasHeight;
    return { px, py };
  }

  /**
   * @desc Converts a canvas pixel x-coordinate back to mathematical world x.
   * @param px          - The pixel x coordinate.
   * @param canvasWidth - The width of the canvas in pixels.
   * @returns {number}  - The corresponding mathematical x value.
   */
  toWorldX(px: number, canvasWidth: number): number {
    return this.xMin + (px / canvasWidth) * (this.xMax - this.xMin);
  }

  /**
   * @desc Converts a canvas pixel y-coordinate back to mathematical world y.
   * @param py           - The pixel y coordinate.
   * @param canvasHeight - The height of the canvas in pixels.
   * @returns {number}  - The corresponding mathematical y value.
   */
  toWorldY(py: number, canvasHeight: number): number {
    return (this.yMin + ((canvasHeight - py) / canvasHeight) * (this.yMax - this.yMin));
  }
}
