/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Apr 22 2026
 * @desc Model
 */

type Point2D = { x: number; y: number };

/** @desc Configuration parameters for generating a Lissajous curve. */
export interface CurveParams {
  amplitudeX: number;
  amplitudeY: number;
  frequencyX: number;
  frequencyY: number;
  phaseShift: number;
}

/** @classdesc Model class for Lissajous curves. */
export class LissajousModel {
  private curve: Point2D[] = [];
  private amplitudeX: number;
  private amplitudeY: number;
  private frequencyX: number;
  private frequencyY: number;
  private phaseShift: number;

  private time: number = 0;
  private readonly STEPS = 2000;

  /**
   * @desc Creates a new LissajousModel with the specified parameters.
   * @param curveParams - Initial curve parameters
   */
  constructor(curveParams: CurveParams) {
    this.amplitudeX = curveParams.amplitudeX;
    this.amplitudeY = curveParams.amplitudeY;
    this.frequencyX = curveParams.frequencyX;
    this.frequencyY = curveParams.frequencyY;
    this.phaseShift = curveParams.phaseShift;
    this.calculateCurve();
  }

  /**
   * @desc Updates the X-axis amplitude and recalculates the curve.
   * @param value - New amplitude value for X-axis
   */
  setAmplitudeX = (value: number): void => { this.amplitudeX = value; this.calculateCurve(); };

  /**
   * @desc Updates the Y-axis amplitude and recalculates the curve.
   * @param value - New amplitude value for Y-axis
   */
  setAmplitudeY = (value: number): void => { this.amplitudeY = value; this.calculateCurve(); };

  /**
   * @desc Updates the X-axis frequency parameter 'a' and recalculates the curve.
   * @param value - New frequency value for X-axis
   */
  setFrequencyX = (value: number): void => { this.frequencyX = value; this.calculateCurve(); };

  /**
   * @desc Updates the Y-axis frequency parameter 'b' and recalculates the curve.
   * @param value - New frequency value for Y-axis
   */
  setFrequencyY = (value: number): void => { this.frequencyY = value; this.calculateCurve(); };

  /**
   * @desc Updates the phase shift φ and recalculates the curve.
   * @param value - New phase shift value (in π radians)
   */
  setPhaseShift = (value: number): void => { this.phaseShift = value; this.calculateCurve(); };

  /**
   * @desc Advances the animation by deltaSec seconds, updating the animated phase.
   * @param deltaSec - Elapsed time in seconds since last tick.
   * @returns true always (animation runs indefinitely).
   */
  tick(deltaSec: number): boolean {
    this.time += deltaSec;
    this.calculateCurve();
    return true;
  }

  /** @desc Samples the parametric Lissajous equations and stores the result. */
  calculateCurve(): void {
    this.curve = [];
    const animatedPhase = this.phaseShift + this.time;
    for (let i = 0; i <= this.STEPS; i++) {
      const t = (i / this.STEPS) * 2 * Math.PI;
      this.curve.push({
        x: this.amplitudeX * Math.sin(this.frequencyX * t + animatedPhase),
        y: this.amplitudeY * Math.sin(this.frequencyY * t),
      });
    }
  }

  /**
   * @desc Returns the current curve points.
   * @returns Array of 2D points representing the Lissajous curve
   */
  getCurve = (): Point2D[] => this.curve;

  /**
   * @desc Returns the current animated phase value.
   * @returns The current animated phase (phaseShift + accumulated time) in π radians
   */
  getAnimatedPhase = (): number => this.phaseShift + this.time;
}
