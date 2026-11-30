/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since May 12 2026
 * @desc IntegralController — wires IntegralModel and IntegralView.
 * @module IntegralController
 */

import { IntegralView } from '../view/IntegralView.js';
import { IntegralModel } from '../model/IntegralModel.js';

/** @classdesc Controller for the Trapezoidal Rule Calculator. */
export class IntegralController {
  private readonly model: IntegralModel = new IntegralModel();
  private readonly view: IntegralView = new IntegralView();

  /** @desc Wires the view callbacks and performs the initial computation */
  constructor() {
    this.view.setOnUpdate(() => { this.handleUpdate(); });
    this.handleUpdate();
  }

  /** @desc Reads the current model state and delegates it to the view for rendering. */
  private render(): void {
    this.view.update(this.model.getState());
  }

  /** @desc Reads form values from the view, asks the model to (re-)compute, then triggers a render. */
  private handleUpdate(): void {
    const values = this.view.getValues();
    this.model.compute(values.expression, values.from, values.to, values.steps);
    this.render();
  }
}
