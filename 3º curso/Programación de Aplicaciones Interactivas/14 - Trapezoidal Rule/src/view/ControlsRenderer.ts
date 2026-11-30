/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since May 12 2026
 * @desc ControlsRenderer — manages the input form panel.
 * @module ControlsRenderer
 */

import { IntegralState } from '../IntegralState.js';

/** @classdesc Sub-renderer responsible for the input controls. */
export class ControlsRenderer {
  private readonly expressionInput: HTMLInputElement = document.getElementById('expression-input') as HTMLInputElement;
  private readonly fromInput: HTMLInputElement = document.getElementById('from-input') as HTMLInputElement;
  private readonly toInput: HTMLInputElement = document.getElementById('to-input') as HTMLInputElement;
  private readonly stepsInput: HTMLInputElement = document.getElementById('steps-input') as HTMLInputElement;
  private readonly updateBtn: HTMLButtonElement = document.getElementById('update-btn') as HTMLButtonElement;
  private readonly errorMsg: HTMLParagraphElement = document.getElementById('error-msg') as HTMLParagraphElement;

  private onUpdate: (() => void) | null = null;

  /**
   * @desc Attaches the Update button listener.
   */
  constructor() {
    this.updateBtn.addEventListener('click', () => {
      if (this.onUpdate) { this.onUpdate(); }
    });

    // Also trigger on Enter inside any input field
    const inputs = [this.expressionInput, this.fromInput, this.toInput, this.stepsInput];
    for (const input of inputs) {
      input.addEventListener('keydown', (e: KeyboardEvent) => {
        if (e.key === 'Enter' && this.onUpdate) { this.onUpdate(); }
      });
    }
  }

  /**
   * @desc Registers the callback fired when the user clicks Update (or presses Enter).
   * @param callback - No-argument handler.
   */
  setOnUpdate(callback: () => void): void {
    this.onUpdate = callback;
  }

  /**
   * @desc Reads and returns the current values from all four form fields.
   * @returns Object with expression string and numeric from/to/steps values.
   */
  getValues(): { expression: string; from: number; to: number; steps: number } {
    return {
      expression: this.expressionInput.value.trim(),
      from: parseFloat(this.fromInput.value),
      to: parseFloat(this.toInput.value),
      steps: parseInt(this.stepsInput.value, 10),
    };
  }

  /**
   * @desc Updates the error message display based on the current state.
   * @param state - Latest integral state from the model.
   */
  update(state: IntegralState): void {
    if (state.error) {
      this.errorMsg.textContent = `Error: ${state.error}`;
      this.errorMsg.style.display = '';
    } else {
      this.errorMsg.textContent = '';
      this.errorMsg.style.display = 'none';
    }
  }
}
