/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Apr 7 2026
 * @desc Axis Renderer
 */

import { Viewport } from './viewport.js';

/** @desc Rendering configuration options accepted by AxisRenderer */
export interface AxisRendererOptions {
  axisColor?: string;
  gridColor?: string;
  labelColor?: string;
  labelFont?: string;
  tickSize?: number;
  tickCount?: number;
}

/** @desc Draws the X and Y coordinate axes */
export class AxisRenderer {
  private readonly axisColor: string;
  private readonly gridColor: string;
  private readonly labelColor: string;
  private readonly labelFont: string;
  private readonly tickSize: number;
  private readonly tickCount: number;

  /**
   * @desc Creates a new axis renderer
   * @param context  - The 2D rendering context of the target canvas
   * @param viewport - The coordinate-space descriptor used for world→pixel mapping
   * @param options  - Optional visual customisation (colours, fonts...)
   */
  constructor(
    private readonly context: CanvasRenderingContext2D,
    private readonly viewport: Viewport,
    options: AxisRendererOptions = {}
  ) {
    this.axisColor  = options.axisColor  ?? '#e6edf3';
    this.gridColor  = options.gridColor  ?? '#21262d';
    this.labelColor = options.labelColor ?? '#8b949e';
    this.labelFont  = options.labelFont  ?? '30px Courier New';
    this.tickSize   = options.tickSize   ?? 6;
    this.tickCount  = options.tickCount  ?? 10;
  }

  /**
   * @desc Draws faint background grid lines aligned with the tick positions
   * @param width  - Canvas width in pixels
   * @param height - Canvas height in pixels
   */
  private drawGrid(width: number, height: number): void {
    this.context.save();
    this.context.strokeStyle = this.gridColor;
    this.context.lineWidth = 1;
    this.context.setLineDash([3, 4]);

    const xStep = this.computeStep(
      this.viewport.getXMin(),
      this.viewport.getXMax()
    );
    const yStep = this.computeStep(
      this.viewport.getYMin(),
      this.viewport.getYMax()
    );

    // Vertical grid lines
    const xStart = Math.ceil(this.viewport.getXMin() / xStep) * xStep;
    for (let xw = xStart; xw <= this.viewport.getXMax(); xw += xStep) {
      const { px } = this.viewport.toCanvas(xw, 0, width, height);
      this.context.beginPath();
      this.context.moveTo(px, 0);
      this.context.lineTo(px, height);
      this.context.stroke();
    }

    // Horizontal grid lines
    const yStart = Math.ceil(this.viewport.getYMin() / yStep) * yStep;
    for (let yw = yStart; yw <= this.viewport.getYMax(); yw += yStep) {
      const { py } = this.viewport.toCanvas(0, yw, width, height);
      this.context.beginPath();
      this.context.moveTo(0, py);
      this.context.lineTo(width, py);
      this.context.stroke();
    }

    this.context.restore();
  }

  /**
   * @desc Draws the main X and Y axis lines
   * @param width - Canvas width in pixels
   * @param height - Canvas height in pixels
   */
  private drawAxes(width: number, height: number): void {
    this.context.save();
    this.context.strokeStyle = this.axisColor;
    this.context.lineWidth = 1.5;
    this.context.setLineDash([]);

    // X axis (y = 0)
    const { py: yAxisPx } = this.viewport.toCanvas(0, 0, width, height);
    this.context.beginPath();
    this.context.moveTo(0, yAxisPx);
    this.context.lineTo(width, yAxisPx);
    this.context.stroke();

    // Y axis (x = 0)
    const { px: xAxisPx } = this.viewport.toCanvas(0, 0, width, height);
    this.context.beginPath();
    this.context.moveTo(xAxisPx, 0);
    this.context.lineTo(xAxisPx, height);
    this.context.stroke();

    this.context.restore();
  }

  /**
   * @desc Draws tick marks and numeric labels along the X axis
   * @param width  - Canvas width in pixels
   * @param height - Canvas height in pixels
   */
  private drawXTicks(width: number, height: number): void {
    this.context.save();
    this.context.strokeStyle  = this.axisColor;
    this.context.fillStyle    = this.labelColor;
    this.context.font         = this.labelFont;
    this.context.textAlign    = 'center';
    this.context.textBaseline = 'top';
    this.context.lineWidth    = 1;

    const { py: yAxisPx } = this.viewport.toCanvas(0, 0, width, height);
    const step = this.computeStep(
      this.viewport.getXMin(),
      this.viewport.getXMax()
    );
    const xStart = Math.ceil(this.viewport.getXMin() / step) * step;

    for (let xw = xStart; xw <= this.viewport.getXMax(); xw += step) {
      if (Math.abs(xw) < step * 0.01) continue; // skip origin label
      const { px } = this.viewport.toCanvas(xw, 0, width, height);
      this.context.beginPath();
      this.context.moveTo(px, yAxisPx - this.tickSize / 2);
      this.context.lineTo(px, yAxisPx + this.tickSize / 2);
      this.context.stroke();
      this.context.fillText(this.formatTick(xw), px, yAxisPx + this.tickSize / 2 + 3);
    }

    this.context.restore();
  }

  /**
   * @desc Draws tick marks and numeric labels along the Y axis
   * @param width  - Canvas width in pixels
   * @param height - Canvas height in pixels
   */
  private drawYTicks(width: number, height: number): void {
    this.context.save();
    this.context.strokeStyle  = this.axisColor;
    this.context.fillStyle    = this.labelColor;
    this.context.font         = this.labelFont;
    this.context.textAlign    = 'right';
    this.context.textBaseline = 'middle';
    this.context.lineWidth    = 1;

    const { px: xAxisPx } = this.viewport.toCanvas(0, 0, width, height);
    const step = this.computeStep(
      this.viewport.getYMin(),
      this.viewport.getYMax()
    );
    const yStart = Math.ceil(this.viewport.getYMin() / step) * step;

    for (let yw = yStart; yw <= this.viewport.getYMax(); yw += step) {
      if (Math.abs(yw) < step * 0.01) continue; // skip origin label
      const { py } = this.viewport.toCanvas(0, yw, width, height);
      this.context.beginPath();
      this.context.moveTo(xAxisPx - this.tickSize / 2, py);
      this.context.lineTo(xAxisPx + this.tickSize / 2, py);
      this.context.stroke();
      this.context.fillText(this.formatTick(yw), xAxisPx - this.tickSize / 2 - 4, py);
    }

    this.context.restore();
  }

  /**
   * @desc Computes a step size for the tick marks on an axis
   * @param min        - Lower boundary of the axis range
   * @param max        - Upper boundary of the axis range
   * @returns {number} - A rounded step value (1, 2 or 5 times a power of 10)
   */
  private computeStep(min: number, max: number): number {
    const rawStep = (max - min) / this.tickCount;
    const magnitude = Math.pow(10, Math.floor(Math.log10(rawStep)));
    const fraction  = rawStep / magnitude;
    if (fraction < 1.5) return 1 * magnitude;
    if (fraction < 3.5) return 2 * magnitude;
    if (fraction < 7.5) return 5 * magnitude;
    return 10 * magnitude;
  }

  /**
   * @desc Formats a tick value as a short string, removing unnecessary decimals
   * @param value      - The numeric tick value
   * @returns {string} - A formatted string representation
   * @private
   */
  private formatTick(value: number): string {
    return parseFloat(value.toPrecision(4)).toString();
  }

  /**
   * @desc Renders the full axis system (grid, axes, ticks, labels) onto the canvas
   * @param canvasWidth  - Canvas width in pixels
   * @param canvasHeight - Canvas height in pixels
   */
  render(canvasWidth: number, canvasHeight: number): void {
    this.drawGrid(canvasWidth, canvasHeight);
    this.drawAxes(canvasWidth, canvasHeight);
    this.drawXTicks(canvasWidth, canvasHeight);
    this.drawYTicks(canvasWidth, canvasHeight);
  }
}
