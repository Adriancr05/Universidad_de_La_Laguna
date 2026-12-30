/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Apr 7 2026
 * @desc Function
 */

/** @desc Interface that every mathematical function must implement */
export interface Function {
  /**
   * @desc Evaluates the function at a given x value
   * @param x - The independent variable value
   * @returns {number} - The computed y value
   */
  evaluate(x: number): number;

  /**
   * @desc Returns a human-readable label used as the plot legend
   * @returns {string} - The string representation of the function
   */
  getLabel(): string;
}
