/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Apr 7 2026
 * @desc User Function
 */

import { Function } from './function.js';

/** @desc A mathematical function whose expression is provided as a string */
export class UserFunction implements Function {
  private readonly compiledNode: any;

  /**
   * @desc Creates a new user function from a math expression string
   * @param expression - A mathjs-compatible expression string
   * @throws {Error}   - If the expression cannot be parsed by mathjs
   */
  constructor(private readonly expression: string) {
    const math = (window as unknown as any).math;
    if (!math) {
      throw new Error(
        'mathjs is not available on the global scope. ' +
        'Make sure the mathjs CDN script is loaded before this module.'
      );
    }
    this.compiledNode = math.compile(expression);
  }

  /**
   * @desc Evaluates the user-supplied expression at x
   * @param x - The independent variable value
   * @returns {number} - The numeric result or 'NaN' if the expression is undefined
   */
  evaluate(x: number): number {
    try {
      const result: unknown = this.compiledNode.evaluate({ x });
      if (typeof result === 'number') return result;
      else return NaN;
    } catch {
      return NaN;
    }
  }

  /**
   * @desc Returns the raw expression string as the legend label
   * @returns {string} - The expression string
   */
  getLabel(): string {
    return this.expression;
  }
}
