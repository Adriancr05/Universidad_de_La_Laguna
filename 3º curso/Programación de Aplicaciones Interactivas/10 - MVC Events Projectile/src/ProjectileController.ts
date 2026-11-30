/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Apr 14 2026
 * @desc MVC Controller
 */

import { Projectile } from './Projectile.js';
import { ProjectileView, ViewState } from './ProjectileView.js';
import { ProjectileModel, LaunchParams, LaunchSummary } from './ProjectileModel.js';

/** @classdesc Coordinates the ProjectileModel and ProjectileView */
export class ProjectileController {
  private readonly model: ProjectileModel = new ProjectileModel();
  private readonly view: ProjectileView = new ProjectileView();;

  private animationFrameId: number | null = null;
  private previousTimestamp: number | null = null;
  private isRunning: boolean = false;
  private scaleSet: boolean = false;

  /** @desc Creates the controller */
  constructor() {
    this.view.onLaunch = (params: LaunchParams) => this.handleLaunch(params);
    this.model.onFinish((summary: LaunchSummary) => {
      this.isRunning = false;
      this.view.drawSummary(summary);
      this.view.setLaunchEnabled(true);
      this.render();
    });
    this.view.clearInfo();
    this.render();
  }

  /** @desc Creates a ViewState object from the current model state */
  private createViewState(): ViewState {
    return {
      scale: this.model.getScale(),
      launches: this.model.getLaunches().map(launch => ({
        path: launch.path,
        draw: launch.draw,
        color: launch.color
      })),
      currentParams: this.model.getCurrentParams(),
      liveProjectile: this.model.getProjectile()
    };
  }

  /** @desc Renders the current state by passing a ViewState to the view */
  private render(): void {
    const viewState = this.createViewState();
    this.view.drawMain(viewState);
  }

  /**
   * @desc Starts a new projeectile launch
   * @param params Launch parameters
   */
  private handleLaunch(params: LaunchParams): void {
    if (this.animationFrameId !== null) {
      cancelAnimationFrame(this.animationFrameId);
      this.animationFrameId = null;
    }
    this.isRunning = false;
    this.previousTimestamp = null;

    this.view.clearInfo();
    this.view.setLaunchEnabled(false);

    const tempProjectile = new Projectile(params.initialHeight, params.initialSpeed, params.angleDegrees);
    if (!this.scaleSet) {
      const range = tempProjectile.getTheoreticalRange();
      const maxH = tempProjectile.getTheoreticalMaxHeight();
      const scale = this.view.computeAutoScale(range, Math.max(maxH, 1));
      this.model.setScale(Math.max(scale, 0.1));
      this.scaleSet = true;
    }

    this.model.launch(params);
    this.isRunning = true;
    this.animationFrameId = requestAnimationFrame(this.animationLoop);
  }

  /** @desc Main animation loop for the projectile simulation */
  private animationLoop = (timestamp: number): void => {
    if (!this.isRunning) return;
    if (this.previousTimestamp === null) this.previousTimestamp = timestamp;
    const deltaMs = timestamp - this.previousTimestamp;
    this.previousTimestamp = timestamp;
    const deltaSec = Math.min(deltaMs / 1000, 0.05);
    const alive = this.model.tick(deltaSec);
    this.render();
    if (alive) this.animationFrameId = requestAnimationFrame(this.animationLoop);
  };
}
