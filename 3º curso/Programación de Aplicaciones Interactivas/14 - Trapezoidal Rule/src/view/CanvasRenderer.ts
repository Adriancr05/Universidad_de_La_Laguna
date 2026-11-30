/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since May 12 2026
 * @desc CanvasRenderer — draws the function curve and trapezoids on the HTML canvas.
 * @module CanvasRenderer
 */

import { IntegralState } from '../IntegralState.js';

/** @classdesc Sub-renderer that owns the `<canvas id="integral-canvas">` element. */
export class CanvasRenderer {
  private readonly canvas: HTMLCanvasElement = document.getElementById('integral-canvas') as HTMLCanvasElement;
  private readonly context: CanvasRenderingContext2D = this.canvas.getContext('2d') as CanvasRenderingContext2D;

  private readonly PAD = 55;
  private readonly ACCENT = '#66d85e';

  /**
   * @desc Redraws the entire canvas from the given state.
   * @param state - Latest integral state from the model.
   */
  draw(state: IntegralState): void {
    const { context, canvas } = this;
    // Sync pixel buffer to the element's actual CSS display size
    canvas.width  = canvas.clientWidth  || canvas.width;
    canvas.height = canvas.clientHeight || canvas.height;
    const width = canvas.width;
    const height = canvas.height;

    // 1. Background
    context.clearRect(0, 0, width, height);
    context.fillStyle = '#12122a';
    context.fillRect(0, 0, width, height);

    if (state.curvePoints.length < 2) { return; }
    const { from, to } = state;

    // Determine coordinate ranges
    const allY = state.curvePoints.map((p) => p.y);
    let yMin = Math.min(0, ...allY);
    let yMax = Math.max(0, ...allY);
    const yPad = (yMax - yMin) * 0.18 || 1;
    yMin -= yPad;
    yMax += yPad;

    const xMin = Math.min(from, to);
    const xMax = Math.max(from, to);
    const xRange = xMax - xMin || 1;
    const yRange = yMax - yMin || 1;

    /** Converts a math x to a canvas pixel x. */
    const toCanvasX = (x: number): number =>
      this.PAD + ((x - xMin) / xRange) * (width - 2 * this.PAD);

    /** Converts a math y to a canvas pixel y (inverted axis). */
    const toCanvasY = (y: number): number =>
      height - this.PAD - ((y - yMin) / yRange) * (height - 2 * this.PAD);

    const yZero = toCanvasY(0);

    // 2. Trapezoids
    for (const trap of state.trapezoids) {
      const cx0 = toCanvasX(trap.x0);
      const cx1 = toCanvasX(trap.x1);
      const cy0 = toCanvasY(trap.y0);
      const cy1 = toCanvasY(trap.y1);

      context.beginPath();
      context.moveTo(cx0, yZero);
      context.lineTo(cx0, cy0);
      context.lineTo(cx1, cy1);
      context.lineTo(cx1, yZero);
      context.closePath();
      context.fillStyle = 'rgba(102, 216, 94, 0.22)';
      context.fill();
      context.strokeStyle = this.ACCENT;
      context.lineWidth = 1.5;
      context.stroke();
    }

    // 3. Axes
    context.strokeStyle = '#888';
    context.lineWidth = 1;

    // X axis
    context.beginPath();
    context.moveTo(this.PAD, yZero);
    context.lineTo(width - this.PAD, yZero);
    context.stroke();

    // Y axis (only when x = 0 is within the viewed range)
    if (xMin <= 0 && xMax >= 0) {
      const x0Canvas = toCanvasX(0);
      context.beginPath();
      context.moveTo(x0Canvas, this.PAD);
      context.lineTo(x0Canvas, height - this.PAD);
      context.stroke();
    }

    // 4. Function curve
    context.beginPath();
    context.strokeStyle = '#ffffff';
    context.lineWidth = 2;
    let first = true;
    for (const point of state.curvePoints) {
      const centerX = toCanvasX(point.x);
      const centerY = toCanvasY(point.y);
      if (first) {
        context.moveTo(centerX, centerY);
        first = false;
      } else {
        context.lineTo(centerX, centerY);
      }
    }
    context.stroke();

    // 5. Tick marks & labels
    this.drawTicks(context, xMin, xMax, yMin, yMax, width, height, toCanvasX, toCanvasY, yZero);
  }

  /**
   * @desc Draws labelled tick marks on both axes.
   * @param context - Canvas 2D rendering context.
   * @param xMin - Minimum x value in math space.
   * @param xMax - Maximum x value in math space.
   * @param yMin - Minimum y value in math space.
   * @param yMax - Maximum y value in math space.
   * @param width - Canvas width in pixels.
   * @param height - Canvas height in pixels.
   * @param toCanvasX - Maps math x to canvas x.
   * @param toCanvasY - Maps math y to canvas y.
   * @param yZero - Canvas y pixel coordinate of y = 0.
   */
  private drawTicks(
    context: CanvasRenderingContext2D,
    xMin: number, xMax: number,
    yMin: number, yMax: number,
    width: number, height: number,
    toCanvasX: (x: number) => number,
    toCanvasY: (y: number) => number,
    yZero: number,
  ): void {
    context.fillStyle = '#aaa';
    context.font = '11px sans-serif';

    const xTicks = this.generateTicks(xMin, xMax, 6);
    context.textAlign = 'center';
    context.textBaseline = 'top';
    for (const tick of xTicks) {
      const centerX = toCanvasX(tick);
      if (centerX < this.PAD || centerX > width - this.PAD) { continue; }
      context.beginPath();
      context.moveTo(centerX, yZero - 4);
      context.lineTo(centerX, yZero + 4);
      context.strokeStyle = '#888';
      context.lineWidth   = 1;
      context.stroke();
      context.fillText(tick.toFixed(2), centerX, yZero + 6);
    }

    const yTicks = this.generateTicks(yMin, yMax, 6);
    context.textAlign = 'right';
    context.textBaseline = 'middle';
    for (const tick of yTicks) {
      const centerY = toCanvasY(tick);
      if (centerY < this.PAD || centerY > height - this.PAD) { continue; }
      context.beginPath();
      context.moveTo(this.PAD - 4, centerY);
      context.lineTo(this.PAD + 4, centerY);
      context.strokeStyle = '#888';
      context.lineWidth = 1;
      context.stroke();
      context.fillText(tick.toFixed(2), this.PAD - 7, centerY);
    }
  }

  /**
   * @desc Produces an array of evenly-spaced tick values covering [min, max].
   * @param min - Minimum value.
   * @param max - Maximum value.
   * @param count - Desired number of intervals (ticks = count + 1).
   * @returns Array of tick values.
   */
  private generateTicks(min: number, max: number, count: number): number[] {
    const ticks: number[] = [];
    const step = (max - min) / count;
    for (let i = 0; i <= count; i++) {
      ticks.push(min + i * step);
    }
    return ticks;
  }
}
