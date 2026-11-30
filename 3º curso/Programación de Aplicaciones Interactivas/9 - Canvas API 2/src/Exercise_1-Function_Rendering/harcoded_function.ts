/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Apr 7 2026
 * @desc Harcoded Function
 */

import { Function } from './function.js';

/** @desc A mathematical function whose expression is hard-wired at construction time */
export class HardcodedFunction implements Function {
  /**
   * @desc Creates a new harcoded function
   * @param label   - Display name shown in the legend
   * @param formula - Arrow function that computes y given x
   */
  constructor(
    private readonly label: string,
    private readonly formula: (x: number) => number
  ) {}

  /**
   * @desc Evaluates the hard-wired formula at the given x value
   * @param x          - The independent variable
   * @returns {number} - The computed y value
   */
  public evaluate(x: number): number {
    return this.formula(x);
  }

  /**
   * @desc Returns the display label for this function
   * @returns {string} - The label string provided at construction
   */
  public getLabel(): string {
    return this.label;
  }
}
