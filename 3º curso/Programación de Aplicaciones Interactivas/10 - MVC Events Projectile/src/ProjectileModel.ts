/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Apr 14 2026
 * @desc MVC Model
 */

import { Projectile, Point2D } from './Projectile.js';

/** @desc Data for trajectory display */
export interface LaunchData {
  path: Point2D[];
  color: string;
  draw: boolean;
}

/** @desc Parameters supplied by the user for one launch */
export interface LaunchParams {
  initialHeight: number;
  initialSpeed: number;
  angleDegrees: number;
  drawTrajectory: boolean;
  color: string;
}

/** @desc Summary emitted when a launch finishes */
export interface LaunchSummary {
  time: number;
  range: number;
  maxHeight: number;
}

/** @classdesc Holds all simulation state */
export class ProjectileModel {
  private readonly launches: LaunchData[] = [];

  private projectile: Projectile | null = null;
  private currentParams: LaunchParams | null = null;
  private scale: number = 1;

  private launchListeners: ((data: LaunchParams) => void)[] = [];
  private tickListeners: ((data: Projectile) => void)[] = [];
  private finishListeners: ((data: LaunchSummary) => void)[] = [];

  /** @desc Current projectile */
  getProjectile(): Projectile | null { return this.projectile; }
  /** @desc List of launches */
  getLaunches(): LaunchData[] { return this.launches; }
  /** @desc Current scale */
  getScale(): number { return this.scale; }
  /** @desc Sets the current scale */
  setScale(scale: number): void { this.scale = scale; }
  /** @desc Parameters of the launch */
  getCurrentParams(): LaunchParams | null { return this.currentParams; }

  /** @desc Register an event listener for 'launch' events */
  onLaunch(listener: (data: LaunchParams) => void): void {
    this.launchListeners.push(listener);
  }

  /** @desc Register an event listener for 'tick' events */
  onTick(listener: (data: Projectile) => void): void {
    this.tickListeners.push(listener);
  }

  /** @desc Register an event listener for 'finish' events */
  onFinish(listener: (data: LaunchSummary) => void): void {
    this.finishListeners.push(listener);
  }

  /** @desc Notifies that a new launch has started */
  private emitLaunch(params: LaunchParams): void {
    this.launchListeners.forEach(listener => listener(params));
  }

  /** @desc Notifies about the projectile's current state */
  private emitTick(projectile: Projectile): void {
    this.tickListeners.forEach(listener => listener(projectile));
  }

  /** @desc Notifies that the projectile has landed */
  private emitFinish(summary: LaunchSummary): void {
    this.finishListeners.forEach(listener => listener(summary));
  }

  /** @desc Start a new launch with the given parameters. */
  launch(params: LaunchParams): void {
    this.currentParams = params;
    this.projectile = new Projectile(params.initialHeight, params.initialSpeed, params.angleDegrees);
    this.emitLaunch(params);
  }

  /**
   * @desc Advance simulation
   * @param deltaSec Elapsed time in seconds
   * @return True while in flight and false otherwise
   */
  tick(deltaSec: number): boolean {
    if (!this.projectile) return false;
    const alive = this.projectile.update(deltaSec);
    this.emitTick(this.projectile);
    if (!alive) {
      const summary: LaunchSummary = {
        time: this.projectile.getTime(),
        range: this.projectile.getRange(),
        maxHeight: this.projectile.getMaxHeight(),
      };
      if (this.currentParams) {
        this.launches.push({
          path: this.projectile.getPath(),
          color: this.currentParams.color,
          draw: this.currentParams.drawTrajectory,
        });
      }
      this.emitFinish(summary);
    }
    return alive;
  }
}
