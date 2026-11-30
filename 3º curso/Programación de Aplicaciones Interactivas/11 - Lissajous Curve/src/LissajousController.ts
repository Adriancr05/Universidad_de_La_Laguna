/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Apr 22 2026
 * @desc Controller - Coordinates the interaction between the Lissajous model and view.
 * Handles animation loop, user input binding, and rendering synchronization.
 */

import { LissajousView } from "./LissajousView.js";
import { LissajousModel } from "./LissajousModel.js";

/** @classdesc Controller class for Lissajous curves. */
export class LissajousController {
  private readonly view: LissajousView = new LissajousView();
  private readonly model: LissajousModel = new LissajousModel({
    amplitudeX: 100,
    amplitudeY: 100,
    frequencyX: 6,
    frequencyY: 7,
    phaseShift: 0
  });

  private animationFrameId: number | null = null;
  private previousTimestamp: number | null = null;
  private isAnimated: boolean = true;

  /** @desc Creates a new LissajousController instance. */
  constructor() {
    this.view.setOnTickCallback(() => this.handleAnimation());
    this.bindControls();
    this.render();
    this.animationFrameId = requestAnimationFrame(this.animationLoop);
  }

  /** @desc Renders the current state of the Lissajous curve. */
  private render(): void {
    this.view.clearCanvas();
    this.view.drawGrid();
    this.view.drawCurve(this.model.getCurve());
  }

  /** @desc Handles animation state changes triggered by the view's checkbox. */
  private handleAnimation(): void {
    this.isAnimated = this.view.getIsAnimated();
    if (this.isAnimated) {
      this.previousTimestamp = null;
      this.animationFrameId = requestAnimationFrame(this.animationLoop);
    } else {
      if (this.animationFrameId !== null) {
        cancelAnimationFrame(this.animationFrameId);
        this.animationFrameId = null;
      }
      this.render();
    }
  }

  /** @desc Connects every slider/input pair in the view to the corresponding model setter. */
  private bindControls(): void {
    const controls = this.view.getControls();
    const updateAndRender = (callback: () => void) => {
      callback();
      this.render();
    };
    this.view.bindParamControl(
      controls.amplitudeX.slider,
      controls.amplitudeX.input,
      (value) => updateAndRender(() => this.model.setAmplitudeX(value))
    );
    this.view.bindParamControl(
      controls.amplitudeY.slider,
      controls.amplitudeY.input,
      (value) => updateAndRender(() => this.model.setAmplitudeY(value))
    );
    this.view.bindParamControl(
      controls.frequencyX.slider,
      controls.frequencyX.input,
      (value) => updateAndRender(() => this.model.setFrequencyX(value))
    );
    this.view.bindParamControl(
      controls.frequencyY.slider,
      controls.frequencyY.input,
      (value) => updateAndRender(() => this.model.setFrequencyY(value))
    );
    this.view.bindParamControl(
      controls.phaseShift.slider,
      controls.phaseShift.input,
      (value) => updateAndRender(() => this.model.setPhaseShift(value))
    );
  }

  /**
   * @desc Main animation loop for the Lissajous curve simulation.
   * @param timestamp - The current timestamp provided by requestAnimationFrame.
   */
  private animationLoop = (timestamp: number): void => {
    if (!this.isAnimated) return;
    if (this.previousTimestamp === null) this.previousTimestamp = timestamp;
    const deltaMs = timestamp - this.previousTimestamp;
    this.previousTimestamp = timestamp;
    const deltaSec = Math.min(deltaMs / 1000, 0.05) * 0.15;
    const alive = this.model.tick(deltaSec);
    this.view.updatePhaseShiftDisplay(this.model.getAnimatedPhase());
    this.render();
    if (alive) this.animationFrameId = requestAnimationFrame(this.animationLoop);
  };
}
