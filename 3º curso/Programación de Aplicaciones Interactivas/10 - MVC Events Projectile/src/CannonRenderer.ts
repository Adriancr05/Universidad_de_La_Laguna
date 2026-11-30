/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Apr 14 2026
 * @desc Cannon arrow renderer
 */

import { Point2D } from './Projectile.js';

/** @classdesc Draws the cannon arrow that indicates launch direction and origin */
export class CannonRenderer {
  /**
   * @desc Converts a position in metres to canvas CSS pixels.
   * @param point Position in metres
   * @param scale px per metre
   * @param canvasHeight CSS height of the canvas
   */
  private mToPx(
    point: Point2D,
    scale: number,
    canvasHeight: number
  ): { px: number; py: number } {
    const MARGIN_LEFT = 60;
    const MARGIN_BOTTOM = 40;
    return {
      px: MARGIN_LEFT + point.x * scale,
      py: canvasHeight - MARGIN_BOTTOM - point.y * scale,
    };
  }

  /**
   * @desc Draws an arrow representing the cannon at the launch origin.
   * @param context 2-D rendering context (already DPR-scaled by the caller)
   * @param heightM Launch height in metres (y₀)
   * @param angleDeg Launch angle in degrees above horizontal
   * @param scale px per metre
   * @param canvasHeight CSS height of the canvas
   * @param color Stroke and fill colour for this launch
   */
  render(
    context: CanvasRenderingContext2D,
    heightM: number,
    angleDeg: number,
    scale: number,
    canvasHeight: number,
    color: string
  ): void {
    const origin = this.mToPx({ x: 0, y: heightM }, scale, canvasHeight);
    const rad = (angleDeg * Math.PI) / 180;
    const SHAFT_LENGTH = 30;
    const ex = origin.px + Math.cos(rad) * SHAFT_LENGTH;
    const ey = origin.py - Math.sin(rad) * SHAFT_LENGTH;

    context.save();
    context.strokeStyle = color;
    context.fillStyle = color;
    context.lineWidth = 3;

    context.beginPath();
    context.moveTo(origin.px, origin.py);
    context.lineTo(ex, ey);
    context.stroke();

    const HEAD_LENGTH = 10;
    const HEAD_ANGLE  = 0.35;
    context.beginPath();
    context.moveTo(ex, ey);
    context.lineTo(
      ex - HEAD_LENGTH * Math.cos(rad - HEAD_ANGLE),
      ey + HEAD_LENGTH * Math.sin(rad - HEAD_ANGLE)
    );
    context.lineTo(
      ex - HEAD_LENGTH * Math.cos(rad + HEAD_ANGLE),
      ey + HEAD_LENGTH * Math.sin(rad + HEAD_ANGLE)
    );
    context.closePath();
    context.fill();

    context.restore();
  }
}
