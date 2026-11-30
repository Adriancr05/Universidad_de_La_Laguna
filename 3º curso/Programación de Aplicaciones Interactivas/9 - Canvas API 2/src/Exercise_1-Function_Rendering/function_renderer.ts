/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Apr 7 2026
 * @desc Function Renderer
 */

import { Function } from './function.js';
import { Viewport }  from './viewport.js';

/** @desc Visual configuration options for FunctionRenderer */
export interface FunctionRendererOptions {
  curveColor?: string;
  lineWidth?: number;
  sampleCount?: number;  // Number of points used to approximate the curve
}

/** @desc Renders the curve of a single function onto a canvas context */
export class FunctionRenderer {
  private readonly curveColor: string;
  private readonly lineWidth: number;
  private readonly sampleCount: number;

  /**
   * @desc Creates a new function renderer
   * @param context  - The 2D rendering context to draw on.
   * @param viewport - Coordinate-space descriptor for world→pixel mapping.
   * @param fn       - The mathematical function to plot.
   * @param options  - Optional visual style settings.
   */
  constructor(
    private readonly context: CanvasRenderingContext2D,
    private readonly viewport: Viewport,
    private readonly fn: Function,
    options: FunctionRendererOptions = {}
  ) {
    this.curveColor  = options.curveColor  ?? '#90fb86';
    this.lineWidth   = options.lineWidth   ?? 2;
    this.sampleCount = options.sampleCount ?? 1000;
  }

  /**
   * @desc Samples the function across the x range and draws the polyline
   * @param canvasWidth  - Canvas width in pixels
   * @param canvasHeight - Canvas height in pixels
   */
  private drawCurve(canvasWidth: number, canvasHeight: number): void {
    const context = this.context;
    const xMin = this.viewport.getXMin();
    const xMax = this.viewport.getXMax();
    const step = (xMax - xMin) / this.sampleCount;

    context.save();
    context.strokeStyle = this.curveColor;
    context.lineWidth = this.lineWidth;
    context.lineJoin = 'round';
    context.setLineDash([]);

    context.beginPath();
    let penDown = false;
    for (let i = 0; i <= this.sampleCount; i++) {
      const xw = xMin + i * step;
      const yw = this.fn.evaluate(xw);
      if (!isFinite(yw) || isNaN(yw)) {
        penDown = false;
        continue;
      }
      const { px, py } = this.viewport.toCanvas(xw, yw, canvasWidth, canvasHeight);
      if (!penDown) {
        context.moveTo(px, py);
        penDown = true;
      } else {
        context.lineTo(px, py);
      }
    }
    context.stroke();
    context.restore();
  }

  /**
   * @desc Draws a small colour swatch and the function label
   */
  private drawLegend(): void {
    const context = this.context;
    const label = `f(x) = ${this.fn.getLabel()}`;
    const margin = 40;
    const swatchSize = 40;

    context.save();
    context.fillStyle = this.curveColor;
    context.fillRect(margin, margin, swatchSize, swatchSize);
    context.fillStyle = '#e6edf3';
    context.font = 'bold 40px Courier New';
    context.textBaseline = 'top';
    context.fillText(label, margin + swatchSize + 6, margin);
    context.restore();
  }

  /**
   * @desc Draws the function curve and the legend label onto the canvas
   * @param canvasWidth  - Canvas width in pixels
   * @param canvasHeight - Canvas height in pixels
   */
  render(canvasWidth: number, canvasHeight: number): void {
    this.drawCurve(canvasWidth, canvasHeight);
    this.drawLegend();
  }
}
