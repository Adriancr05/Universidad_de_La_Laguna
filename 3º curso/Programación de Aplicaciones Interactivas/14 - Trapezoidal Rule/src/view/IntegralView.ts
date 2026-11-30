/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since May 12 2026
 * @desc IntegralView — assembles the three sub-renderers into the full application view.
 * @module IntegralView
 */

import { IntegralState } from '../IntegralState.js';
import { CanvasRenderer } from './CanvasRenderer.js';
import { ResultRenderer } from './ResultRenderer.js';
import { ControlsRenderer } from './ControlsRenderer.js';

/** @classdesc Main view for the Trapezoidal Rule Calculator. */
export class IntegralView {
  private readonly controls: ControlsRenderer = new ControlsRenderer();
  private readonly canvas: CanvasRenderer = new CanvasRenderer();
  private readonly result: ResultRenderer = new ResultRenderer();

  /**
   * @desc Registers the callback..
   * @param callback - No-argument handler..
   */
  setOnUpdate(callback: () => void): void {
    this.controls.setOnUpdate(callback);
  }

  /**
   * @desc Reads and returns the current form values.
   * @returns Object with the four integral parameters.
   */
  getValues(): { expression: string; from: number; to: number; steps: number } {
    return this.controls.getValues();
  }

  /**
   * @desc Distributes the latest model state to all three sub-renderers.
   * @param state - Immutable state snapshot from the model.
   */
  update(state: IntegralState): void {
    this.controls.update(state);
    this.canvas.draw(state);
    this.result.update(state);
  }
}
