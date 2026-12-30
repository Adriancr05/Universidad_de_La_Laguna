/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Apr 7 2026
 * @desc Ellipse Renderer
 */

import { Viewport } from './viewport.js';

/** @desc Renders an ellipse defined by parametric equations onto a canvas */
export class EllipseRenderer {
  private readonly sampleCount: number = 1000;
  private readonly curveColor: string = '#90fb86';
  private readonly lineWidth: number = 2;

  /**
   * @desc Creates a new ellipse renderer
   * @param context   - The 2D rendering context to draw on.
   * @param viewport  - Coordinate-space descriptor for world→pixel mapping.
   * @param centre_x  - h: x coordinate of the centre
   * @param centre_y  - k: y coordinate of the centre
   * @param radius_x  - A: semi-axis along x
   * @param radius_y  - B: semi-axis along y
   */
  constructor(
    private readonly context: CanvasRenderingContext2D,
    private readonly viewport: Viewport,
    private readonly centre_x: number,
    private readonly centre_y: number,
    private readonly radius_x: number,
    private readonly radius_y: number,
  ) {}

  /**
   * @desc Draws the ellipse by sampling t in [0, 2π] and plotting (A·cos(t)+h, B·sin(t)+k)
   * @param canvasWidth  - Canvas width in pixels
   * @param canvasHeight - Canvas height in pixels
   */
  render(canvasWidth: number, canvasHeight: number): void {
    const context = this.context;
    const TWO_PI = 2 * Math.PI;

    context.save();
    context.strokeStyle = this.curveColor;
    context.lineWidth = this.lineWidth;
    context.lineJoin = 'round';
    context.setLineDash([]);
    context.beginPath();

    for (let i = 0; i <= this.sampleCount; i++) {
      const t = (i / this.sampleCount) * TWO_PI;
      const xw = this.radius_x * Math.cos(t) + this.centre_x;
      const yw = this.radius_y * Math.sin(t) + this.centre_y;
      const { px, py } = this.viewport.toCanvas(xw, yw, canvasWidth, canvasHeight);
      if (i === 0) {
        context.moveTo(px, py);
      } else {
        context.lineTo(px, py);
      }
    }

    context.closePath();
    context.stroke();
    context.restore();
  }
}