/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Apr 7 2026
 * @desc Ellipse Controller - Handles UI logic separately from main
 */

import { EllipsePlotter } from './ellipse_plotter.js';

/** @desc Manages the ellipse rendering UI and user interactions */
export class EllipseController {
  private readonly canvas: HTMLCanvasElement;
  private readonly ellipsePlotter: EllipsePlotter;
  private readonly centreXInput: HTMLInputElement;
  private readonly centreYInput: HTMLInputElement;
  private readonly radiusXInput: HTMLInputElement;
  private readonly radiusYInput: HTMLInputElement;
  private readonly submitButton: HTMLButtonElement;
  private readonly statusSpan: HTMLElement;

  /**
   * @desc Creates a new ellipse controller
   * @param canvasId - The ID of the canvas element
   * @throws {Error} - If any required DOM element is not found
   */
  constructor(canvasId: string) {
    this.canvas = document.getElementById(canvasId) as HTMLCanvasElement;
    if (!this.canvas) {
      throw new Error(`Canvas element with id "${canvasId}" not found`);
    }

    this.ellipsePlotter = new EllipsePlotter(this.canvas);

    // Get UI elements
    this.centreXInput = document.getElementById('centreX') as HTMLInputElement;
    this.centreYInput = document.getElementById('centreY') as HTMLInputElement;
    this.radiusXInput = document.getElementById('radiusX') as HTMLInputElement;
    this.radiusYInput = document.getElementById('radiusY') as HTMLInputElement;
    this.submitButton = document.getElementById('fnSubmit') as HTMLButtonElement;
    this.statusSpan = document.getElementById('fnStatus') as HTMLElement;

    if (!this.centreXInput || !this.centreYInput || !this.radiusXInput || 
        !this.radiusYInput || !this.submitButton || !this.statusSpan) {
      throw new Error('Required UI elements not found');
    }

    this.attachEventListeners();
    this.setInitialValues();
  }

  /**
   * @desc Sets the initial ellipse values (h=0, k=0, A=4, B=2)
   */
  private setInitialValues(): void {
    this.centreXInput.value = '0';
    this.centreYInput.value = '0';
    this.radiusXInput.value = '4';
    this.radiusYInput.value = '2';
    this.drawEllipse();
  }

  /**
   * @desc Attaches all event listeners for user interactions
   */
  private attachEventListeners(): void {
    this.submitButton.addEventListener('click', () => {
      this.drawEllipse();
    });

    this.centreXInput.addEventListener('keydown', (event: KeyboardEvent) => {
      if (event.key === 'Enter') this.drawEllipse();
    });

    this.centreYInput.addEventListener('keydown', (event: KeyboardEvent) => {
      if (event.key === 'Enter') this.drawEllipse();
    });

    this.radiusXInput.addEventListener('keydown', (event: KeyboardEvent) => {
      if (event.key === 'Enter') this.drawEllipse();
    });

    this.radiusYInput.addEventListener('keydown', (event: KeyboardEvent) => {
      if (event.key === 'Enter') this.drawEllipse();
    });

    window.addEventListener('resize', () => {
      this.handleResize();
    });
  }

  /**
   * @desc Handles window resize events
   */
  private handleResize(): void {
    const devicePixelRatio = window.devicePixelRatio ?? 1;
    const rectangle = this.canvas.getBoundingClientRect();
    this.canvas.width = Math.round(rectangle.width * devicePixelRatio);
    this.canvas.height = Math.round(rectangle.height * devicePixelRatio);
    
    const centreX = parseFloat(this.centreXInput.value);
    const centreY = parseFloat(this.centreYInput.value);
    const radiusX = parseFloat(this.radiusXInput.value);
    const radiusY = parseFloat(this.radiusYInput.value);
    
    if (!isNaN(centreX) && !isNaN(centreY) && !isNaN(radiusX) && !isNaN(radiusY)) {
      this.ellipsePlotter.redraw(centreX, centreY, radiusX, radiusY);
    }
  }

  /**
   * @desc Reads input values and draws the ellipse
   */
  private drawEllipse(): void {
    const centreX = parseFloat(this.centreXInput.value);
    const centreY = parseFloat(this.centreYInput.value);
    const radiusX = parseFloat(this.radiusXInput.value);
    const radiusY = parseFloat(this.radiusYInput.value);

    if (isNaN(centreX) || isNaN(centreY) || isNaN(radiusX) || isNaN(radiusY)) {
      this.statusSpan.textContent = 'Error: all fields must contain valid numbers';
      this.statusSpan.classList.add('error');
      return;
    }

    if (radiusX <= 0 || radiusY <= 0) {
      this.statusSpan.textContent = 'Error: semi-axes A and B must be positive numbers';
      this.statusSpan.classList.add('error');
      return;
    }

    try {
      this.ellipsePlotter.draw(centreX, centreY, radiusX, radiusY);
      this.statusSpan.textContent = `Ellipse: centre (${centreX}, ${centreY}), A=${radiusX}, B=${radiusY}`;
      this.statusSpan.classList.remove('error');
    } catch (error) {
      this.statusSpan.textContent = `Error: ${(error as Error).message}`;
      this.statusSpan.classList.add('error');
    }
  }

  /**
   * @desc Public method to manually trigger a redraw with current values
   */
  redraw(): void {
    this.drawEllipse();
  }
}