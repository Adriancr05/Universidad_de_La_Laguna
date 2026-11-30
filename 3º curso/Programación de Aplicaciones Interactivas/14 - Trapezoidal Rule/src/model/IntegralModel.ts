/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since May 12 2026
 * @desc IntegralModel — computes the trapezoidal-rule approximation of a definite integral.
 * @module IntegralModel
 */

import { create, all } from 'mathjs';
import { IntegralState, TrapezoidData, CurvePoint } from '../IntegralState.js';

/** @classdesc Model for the Trapezoidal Rule Calculator. */
export class IntegralModel {
  private expression: string = 'sin(x)';
  private from: number = 0;
  private to: number = Math.PI;
  private steps: number = 5;
  private result: number | null = null;
  private error: string | null = null;
  private trapezoids: TrapezoidData[] = [];
  private curvePoints: CurvePoint[] = [];

  private readonly math = create(all);
  private readonly CURVE_SAMPLE_COUNT = 200;

  /**
   * @desc Computes the trapezoidal approximation for the given parameters.
   * @param expression - Mathematical expression in terms of x (e.g. "sin(x)").
   * @param from - Lower integration bound.
   * @param to - Upper integration bound.
   * @param steps - Number of equal-width trapezoids (clamped to [1, 10000]).
   */
  compute(expression: string, from: number, to: number, steps: number): void {
    this.expression = expression;
    this.from = from;
    this.to = to;
    this.steps = Math.max(1, Math.min(10000, Math.floor(steps)));
    this.error = null;
    this.result = null;
    this.trapezoids = [];
    this.curvePoints = [];

    if (!expression.trim()) {
      this.error = 'Expression cannot be empty.';
      return;
    }

    if (!isFinite(from) || !isFinite(to)) {
      this.error = 'Bounds must be finite numbers.';
      return;
    }

    try {
      const h = (this.to - this.from) / this.steps;
      let total = 0;

      for (let i = 0; i < this.steps; i++) {
        const x0 = this.from + i * h;
        const x1 = this.from + (i + 1) * h;
        const y0 = this.evaluateAt(x0);
        const y1 = this.evaluateAt(x1);
        const area = (h * (y0 + y1)) / 2;
        total += area;
        this.trapezoids.push({ x0, x1, y0, y1, area });
      }

      this.result = total;
      this.curvePoints = this.sampleCurve();
    } catch (err) {
      this.error = err instanceof Error ? err.message : String(err);
    }
  }

  /**
   * @desc Returns a read-only snapshot of the current model state.
   * @returns Immutable {@link IntegralState} snapshot.
   */
  getState(): IntegralState {
    return {
      expression: this.expression,
      from: this.from,
      to: this.to,
      steps: this.steps,
      result: this.result,
      error: this.error,
      trapezoids: [...this.trapezoids],
      curvePoints: [...this.curvePoints],
    };
  }

  /**
   * @desc Evaluates the stored expression at a single x value.
   * @param x - The value to substitute for the variable x.
   * @returns Numeric result of f(x).
   * @throws If the expression is invalid or evaluation fails.
   */
  evaluateAt(x: number): number {
    const result = this.math.evaluate(this.expression, { x });
    if (typeof result !== 'number' || !isFinite(result)) {
      throw new Error(`f(${x}) is not a finite number.`);
    }
    return result;
  }

  /**
   * @desc Samples the curve.
   * @returns Array of (x, y) curve points.
   */
  private sampleCurve(): CurvePoint[] {
    const points: CurvePoint[] = [];
    const range = this.to - this.from;
    for (let i = 0; i <= this.CURVE_SAMPLE_COUNT; i++) {
      const x = this.from + (i / this.CURVE_SAMPLE_COUNT) * range;
      try {
        const y = this.evaluateAt(x);
        points.push({ x, y });
      } catch {
        // Skip unevaluable points (discontinuities, domain errors, etc.)
      }
    }
    return points;
  }
}
