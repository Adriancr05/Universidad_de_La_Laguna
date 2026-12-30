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

import { Function }         from './function.js';
import { Viewport }         from './viewport.js';
import { AxisRenderer }     from './axis_renderer.js';
import { FunctionRenderer } from './function_renderer.js';

/** @desc Facade that coordinates all rendering sub-systems */
export class FunctionPlotter {
  private readonly context: CanvasRenderingContext2D;
  private readonly viewport: Viewport;

  /**
   * @desc Creates a function plotter bound to the provided canvas.
   * @param canvas   - The '<canvas>' HTML element to render into.
   * @throws {Error} - If the canvas does not support a 2D context.
   */
  constructor(private readonly canvas: HTMLCanvasElement) {
    const context = canvas.getContext('2d');
    if (!context) throw new Error('Unable to obtain a 2D rendering context.');
    this.context = context;
    this.fitToParent();
    this.viewport = new Viewport(-10, 10, -5, 5);
  }

  /**
   * @desc Resizes the canvas pixel buffer to match the current CSS display size
   */
  private fitToParent(): void {
    const dpr = window.devicePixelRatio ?? 1;
    const rect = this.canvas.getBoundingClientRect();
    this.canvas.width = Math.round(rect.width  * dpr);
    this.canvas.height = Math.round(rect.height * dpr);
    this.context.scale(dpr, dpr);
  }

  /**
   * @desc Replaces the mathematical coordinate window used for all subsequent draws
   * @param xMin - Left x boundary
   * @param xMax - Right x boundary
   * @param yMin - Bottom y boundary
   * @param yMax - Top y boundary
   */
  setViewport(xMin: number, xMax: number, yMin: number, yMax: number): void {
    this.viewport.setXMin(xMin);
    this.viewport.setXMax(xMax);
    this.viewport.setYMin(yMin);
    this.viewport.setYMax(yMax);
  }

  /**
   * @desc Clears the canvas and renders the given function with axes
   * @param fn - The mathematical function to plot.
   */
  draw(fn: Function): void {
    const { width, height } = this.canvas;

    // Clear background
    this.context.fillStyle = '#111111';
    this.context.fillRect(0, 0, width, height);

    // Draw axes
    const axisRenderer = new AxisRenderer(this.context, this.viewport);
    axisRenderer.render(width, height);

    // Draw function curve and legend
    const functionRenderer = new FunctionRenderer(this.context, this.viewport, fn);
    functionRenderer.render(width, height);
  }

  /**
   * @desc Convenience alias for draw
   * @param fn - The mathematical function to re-render.
   */
  redraw(fn: Function): void {
    this.draw(fn);
  }
}
