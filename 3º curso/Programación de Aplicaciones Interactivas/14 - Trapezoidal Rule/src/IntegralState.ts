/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since May 12 2026
 * @desc IntegralState — shared state interfaces for the Trapezoidal Rule Calculator.
 * @module IntegralState
 */

/** @desc Represents the area and corner points of a single trapezoid. */
export interface TrapezoidData {
  x0: number;
  x1: number;
  y0: number;
  y1: number;
  area: number;
}

/** @desc A single (x, y) point on the function curve. */
export interface CurvePoint {
  x: number;
  y: number;
}

/** @desc Complete snapshot of the integral calculator state. */
export interface IntegralState {
  expression: string;
  from: number;
  to: number;
  steps: number;
  result: number | null;
  error: string | null;
  trapezoids: TrapezoidData[];
  curvePoints: CurvePoint[];
}
