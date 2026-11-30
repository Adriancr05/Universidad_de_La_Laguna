/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Apr 14 2026
 * @desc MVC View
 */

import { AxesRenderer } from './AxesRenderer.js';
import { CannonRenderer } from './CannonRenderer.js';
import { Projectile, Point2D } from './Projectile.js';
import { LaunchParams, LaunchSummary } from './ProjectileModel.js';

/** @desc State needed by the view */
export interface ViewState {
  scale: number;
  launches: { path: Point2D[]; draw: boolean; color: string; }[];
  currentParams: {
    initialHeight: number;
    angleDegrees: number;
    drawTrajectory: boolean;
    color: string;
  } | null;
  liveProjectile: Projectile | null;
}

/** @classdesc Manages the HTML structure, canvas rendering and UI controls */
export class ProjectileView {
  private static readonly LAYOUT = {
    header: 60, infoCanvas: 50, controls: 80,
    footer: 28, gap: 8
  };

  private static readonly MARGIN_LEFT = 60;
  private static readonly MARGIN_BOTTOM = 40;
  private static readonly MARGIN_RIGHT = 40;
  private static readonly MARGIN_TOP = 40;

  private colorIndex: number = 0;
  private static readonly LAUNCH_COLORS = [
    '#e74c3c', '#3498db', '#2ecc71', '#f39c12',
    '#9b59b6', '#1abc9c', '#e67e22', '#16a085',
  ];

  private readonly header: HTMLElement;
  private readonly mainCanvas: HTMLCanvasElement;
  private readonly mainContext: CanvasRenderingContext2D;
  private readonly infoCanvas: HTMLCanvasElement;
  private readonly infoContext: CanvasRenderingContext2D;
  private readonly controls: HTMLDivElement;
  private readonly footer: HTMLElement;

  private readonly heightInput: HTMLInputElement;
  private readonly speedInput: HTMLInputElement;
  private readonly angleInput: HTMLInputElement;
  private readonly drawCheckbox: HTMLInputElement;
  private readonly launchButton: HTMLButtonElement;

  private readonly axesRenderer: AxesRenderer = new AxesRenderer();
  private readonly cannonRenderer: CannonRenderer = new CannonRenderer();

  onLaunch: ((params: LaunchParams) => void) | null = null;

  /** @desc Builds the page structure */
  constructor() {
    this.header = document.createElement('header');
    this.header.innerHTML = `
      <h1>Projectile Trajectory</h1>
      <a href="../public/index.html">⌂ Home</a>
    `;
    document.body.appendChild(this.header);

    this.mainCanvas = document.createElement('canvas');
    this.mainCanvas.id = 'mainCanvas';
    document.body.appendChild(this.mainCanvas);
    this.mainContext = this.mainCanvas.getContext('2d')!;

    this.infoCanvas = document.createElement('canvas');
    this.infoCanvas.id = 'infoCanvas';
    document.body.appendChild(this.infoCanvas);
    this.infoContext = this.infoCanvas.getContext('2d')!;

    this.controls = document.createElement('div');
    this.controls.innerHTML = `
      <p>
        <label>Initial Height (m) <input
          type="number"
          id="heightInput"
          value="0"
          min="0"
          max="500"
          step="1">
        </label> &nbsp;&nbsp;&nbsp;
        <label>Initial Velocity (m/s) <input
          type="number"
          id="speedInput"
          value="50"
          min="0"
          max="500"
          step="1">
        </label> &nbsp;&nbsp;&nbsp;
        <label>Angle (deg) <input
          type="number"
          id="angleInput"
          value="45"
          min="-90"
          max="90"
          step="1">
        </label>
      </p>
      <p>
        <label class="checkbox-label"><input
          type="checkbox"
          id="drawCheck"
          checked> Draw Trajectory
        </label> &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;
        <button id="launchBtn">▶ Launch</button>
      </p>
    `;
    document.body.appendChild(this.controls);

    this.footer = document.createElement('footer');
    this.footer.innerHTML = `
      <p>Programación de Aplicaciones Interactivas</p>
      <p>Grado en Ingeniería Informática</p>
    `;
    document.body.appendChild(this.footer);

    this.heightInput = document.getElementById('heightInput') as HTMLInputElement;
    this.speedInput = document.getElementById('speedInput') as HTMLInputElement;
    this.angleInput = document.getElementById('angleInput') as HTMLInputElement;
    this.drawCheckbox = document.getElementById('drawCheck') as HTMLInputElement;
    this.launchButton = document.getElementById('launchBtn') as HTMLButtonElement;

    this.launchButton.addEventListener('click', () => this.handleLaunchClick());

    this.applyLayout();
    this.resizeCanvases();
    window.addEventListener('resize', () => {
      this.applyLayout();
      this.resizeCanvases();
    });
  }

  /** @desc Calculates and assigns positions to every element */
  private applyLayout(): void {
    const fixedHeight =
      ProjectileView.LAYOUT.header +
      ProjectileView.LAYOUT.infoCanvas +
      ProjectileView.LAYOUT.controls +
      ProjectileView.LAYOUT.footer +
      ProjectileView.LAYOUT.gap * 4;

    const mainCanvasHeight = Math.max(window.innerHeight - fixedHeight, 100);

    this.header.style.height = `${ProjectileView.LAYOUT.header}px`;
    this.mainCanvas.style.height = `${mainCanvasHeight}px`;
    this.infoCanvas.style.height = `${ProjectileView.LAYOUT.infoCanvas}px`;
    this.controls.style.height = `${ProjectileView.LAYOUT.controls}px`;
    this.footer.style.height = `${ProjectileView.LAYOUT.footer}px`;

    const elements: HTMLElement[] = [
      this.header, this.mainCanvas, this.infoCanvas, this.controls, this.footer,
    ];
    for (const element of elements) {
      element.style.width = '100%';
      element.style.position = 'absolute';
      element.style.left = '0';
    }
    this.mainCanvas.style.display = 'block';
    this.infoCanvas.style.display = 'block';
    this.controls.style.display = 'flex';
    this.controls.style.flexDirection = 'column';
    this.controls.style.alignItems = 'center';
    this.controls.style.justifyContent = 'center';

    let top = 0;
    for (let i = 0; i < elements.length; i++) {
      elements[i].style.top = `${top}px`;
      const elementHeight = parseInt(elements[i].style.height, 10);
      top += elementHeight + (i < elements.length - 1 ? ProjectileView.LAYOUT.gap : 0);
    }

    document.body.style.overflow = 'hidden';
    document.body.style.height = '100vh';
    document.body.style.position = 'relative';
  }

  /** @desc Resizes both canvases to match their CSS size at the current DPR */
  private resizeCanvases(): void {
    const dpr = window.devicePixelRatio || 1;

    const mainRect = this.mainCanvas.getBoundingClientRect();
    this.mainCanvas.width  = Math.round(mainRect.width  * dpr);
    this.mainCanvas.height = Math.round(mainRect.height * dpr);

    const infoRect = this.infoCanvas.getBoundingClientRect();
    this.infoCanvas.width  = Math.round(infoRect.width  * dpr);
    this.infoCanvas.height = Math.round(infoRect.height * dpr);
  }

  /** @desc CSS size of the main canvas */
  private getMainCanvasSize(): { width: number; height: number } {
    const rect = this.mainCanvas.getBoundingClientRect();
    return { width: rect.width, height: rect.height };
  }

  /** @desc Convert a position in metres to canvas CSS pixels */
  private mToPx(
    point: Point2D,
    scale: number,
    canvasHeight: number
  ): { px: number; py: number } {
    return {
      px: ProjectileView.MARGIN_LEFT + point.x * scale,
      py: canvasHeight - ProjectileView.MARGIN_BOTTOM - point.y * scale,
    };
  }

  /** @desc Draws the trajectory of the projectile */
  private drawPath(
    context: CanvasRenderingContext2D,
    path: Point2D[],
    color: string,
    canvasHeight: number,
    scale: number
  ): void {
    context.beginPath();
    context.strokeStyle = color;
    context.lineWidth = 1.5;
    context.setLineDash([4, 3]);
    const first = this.mToPx(path[0], scale, canvasHeight);
    context.moveTo(first.px, first.py);
    for (let i = 1; i < path.length; i++) {
      const { px, py } = this.mToPx(path[i], scale, canvasHeight);
      context.lineTo(px, py);
    }
    context.stroke();
    context.setLineDash([]);
  }

  /** @desc Calls the onLaunch function */
  private handleLaunchClick(): void {
    const height = parseFloat(this.heightInput.value);
    const speed = parseFloat(this.speedInput.value);
    const angle = parseFloat(this.angleInput.value);
    if (isNaN(height) || isNaN(speed) || isNaN(angle)) return;
    const color = ProjectileView.LAUNCH_COLORS[this.colorIndex % ProjectileView.LAUNCH_COLORS.length];
    this.colorIndex++;
    this.onLaunch?.({
      initialHeight: Math.max(1, height),
      initialSpeed: Math.max(0, speed),
      angleDegrees: Math.min(90, Math.max(-90, angle)),
      drawTrajectory: this.drawCheckbox.checked,
      color,
    });
  }

  /** @desc Computes a scale so the first trajectory fits comfortably in the canvas */
  computeAutoScale(rangeM: number, maxHeightM: number): number {
    const { width, height } = this.getMainCanvasSize();
    const usableWidth = width - ProjectileView.MARGIN_LEFT - ProjectileView.MARGIN_RIGHT;
    const usableHeight = height - ProjectileView.MARGIN_BOTTOM - ProjectileView.MARGIN_TOP;
    const scaleX = usableWidth / rangeM;
    const scaleY = usableHeight / maxHeightM;
    return Math.min(scaleX, scaleY);
  }

  /**
   * @desc Full redraw of the main canvas.
   * @param viewState Current application state
   */
  drawMain(viewState: ViewState): void {
    const dpr = window.devicePixelRatio || 1;
    const { width, height } = this.getMainCanvasSize();
    const context = this.mainContext;
    context.save();
    context.scale(dpr, dpr);
    context.fillStyle = '#111';
    context.fillRect(0, 0, width, height);
    const scale = viewState.scale;
    if (scale <= 0) { context.restore(); return; }
    this.axesRenderer.render(context, width, height, scale);
    for (const launch of viewState.launches) {
      if (launch.draw && launch.path.length > 1) {
        this.drawPath(context, launch.path, launch.color, height, scale);
      }
    }
    if (viewState.liveProjectile && viewState.currentParams) {
      const { color, initialHeight, angleDegrees, drawTrajectory } = viewState.currentParams;
      const path = viewState.liveProjectile.getPath();
      if (path.length > 1 && drawTrajectory) {
        this.drawPath(context, path, color, height, scale);
      }
      this.cannonRenderer.render(context, initialHeight, angleDegrees, scale, height, color);
      const pos = viewState.liveProjectile.getPosition();
      const { px, py } = this.mToPx(pos, scale, height);
      context.beginPath();
      context.fillStyle   = color;
      context.arc(px, py, 8, 0, Math.PI * 2);
      context.fill();
    }
    context.restore();
  }

  /** @desc Clears the info canvas */
  clearInfo(): void {
    const dpr = window.devicePixelRatio || 1;
    const { width, height } = this.infoCanvas.getBoundingClientRect();
    this.infoContext.save();
    this.infoContext.scale(dpr, dpr);
    this.infoContext.fillStyle = '#111';
    this.infoContext.fillRect(0, 0, width, height);
    this.infoContext.restore();
  }

  /** @desc Draws the summary onto the info canvas */
  drawSummary(summary: LaunchSummary): void {
    const dpr = window.devicePixelRatio || 1;
    const { width, height } = this.infoCanvas.getBoundingClientRect();
    this.infoContext.save();
    this.infoContext.scale(dpr, dpr);
    this.infoContext.fillStyle = '#111';
    this.infoContext.fillRect(0, 0, width, height);

    this.infoContext.font = 'bold 13px "Courier New", monospace';
    this.infoContext.fillStyle = '#66d85e';
    const centerY = height / 2;
    const column = width / 3;

    this.infoContext.textAlign = 'center';
    this.infoContext.fillText(`t = ${summary.time.toFixed(2)} s`, column * 0.5, centerY - 6);
    this.infoContext.fillText(`x = ${summary.range.toFixed(1)} m`, column * 1.5, centerY - 6);
    this.infoContext.fillText(`y = ${summary.maxHeight.toFixed(1)} m`, column * 2.5, centerY - 6);

    this.infoContext.font = '11px "Courier New", monospace';
    this.infoContext.fillStyle = '#ccc';
    this.infoContext.fillText('Time', column * 0.5, centerY + 10);
    this.infoContext.fillText('Range', column * 1.5, centerY + 10);
    this.infoContext.fillText('Max Height', column * 2.5, centerY + 10);

    this.infoContext.restore();
  }

  /** @desc Handles the state of the launch button */
  setLaunchEnabled(enabled: boolean): void {
    this.launchButton.disabled = !enabled;
    this.launchButton.textContent = enabled ? '▶ Launch' : '⏳ In flight...';
  }
}
