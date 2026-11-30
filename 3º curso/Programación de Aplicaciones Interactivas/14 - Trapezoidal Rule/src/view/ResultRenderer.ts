/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since May 12 2026
 * @desc ResultRenderer — displays the computed integral approximation.
 * @module ResultRenderer
 */

import { IntegralState } from '../IntegralState.js';

/** @classdesc Sub-renderer responsible for the result area below the canvas. */
export class ResultRenderer {
  private readonly resultValue: HTMLElement = document.getElementById('result-value') as HTMLElement;

  /**
   * @desc Updates the displayed result based on the latest model state.
   * @param state - Latest integral state from the model.
   */
  update(state: IntegralState): void {
    if (state.result !== null && state.error === null) {
      this.resultValue.textContent = state.result.toFixed(7);
    } else {
      this.resultValue.textContent = '—';
    }
  }
}
