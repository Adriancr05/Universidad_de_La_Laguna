/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Apr 22 2026
 * @desc View
 */

type Point2D = { x: number; y: number };

/** @classdesc View class for Lissajous curves. */
export class LissajousView {
  private readonly GRID_COLOR = '#222';
  private readonly CURVE_COLOR = '#ccc';

  private readonly header: HTMLElement;
  private readonly bodyDiv: HTMLDivElement;
  private readonly canvasDiv: HTMLDivElement;
  private readonly canvas: HTMLCanvasElement;
  private readonly context: CanvasRenderingContext2D;
  private readonly controls: HTMLDivElement;
  private readonly footer: HTMLElement;

  private readonly amplitudeXInput: HTMLInputElement;
  private readonly amplitudeYInput: HTMLInputElement;
  private readonly frequencyXInput: HTMLInputElement;
  private readonly frequencyYInput: HTMLInputElement;
  private readonly phaseShiftInput: HTMLInputElement;

  private readonly amplitudeXSlider: HTMLInputElement;
  private readonly amplitudeYSlider: HTMLInputElement;
  private readonly frequencyXSlider: HTMLInputElement;
  private readonly frequencyYSlider: HTMLInputElement;
  private readonly phaseShiftSlider: HTMLInputElement;

  private readonly animateCheckbox: HTMLInputElement;
  private isAnimated: boolean = true;

  private onTickCallback: (() => void) | null = null;

  /** @desc Creates the structure of the html */
  constructor() {
    document.documentElement.style.cssText = `
      height: 100%;
      margin: 0;
      padding: 0;
      overflow: hidden;
    `;
    document.body.style.cssText = `
      height: 100%;
      margin: 0;
      padding: 0;
      display: flex;
      flex-direction: column;
      overflow: hidden;
      box-sizing: border-box;
    `;

    this.header = document.createElement('header');
    this.header.innerHTML = `
      <h1>Lissajous Curve</h1>
      <a href="../public/index.html">⌂ Home</a>
    `;
    document.body.appendChild(this.header);

    this.bodyDiv = document.createElement('div');
    this.bodyDiv.id = 'mainDiv';
    this.bodyDiv.setAttribute('class', 'columns');
    this.bodyDiv.style.cssText = `
      flex: 1 1 0;
      min-height: 0;
      margin: 0;
    `;
    document.body.appendChild(this.bodyDiv);

    this.canvasDiv = document.createElement('div');
    this.canvasDiv.id = 'canvasDiv';
    this.canvasDiv.setAttribute('class', 'column is-three-quarters');
    this.canvasDiv.style.cssText = `
      display: flex;
      flex-direction: column;
      padding: 0;
      min-height: 0;
    `;
    this.bodyDiv.appendChild(this.canvasDiv);

    this.canvas = document.createElement('canvas');
    this.canvas.id = 'mainCanvas';
    this.canvas.style.cssText = `
      flex: 1 1 0;
      width: 100%;
      min-height: 0;
      display: block;
    `;
    this.canvasDiv.appendChild(this.canvas);
    this.context = this.canvas.getContext('2d')!;

    this.controls = document.createElement('div');
    this.controls.id = 'controls';
    this.controls.setAttribute('class', 'column is-one-quarter');
    this.controls.innerHTML = `
      <p>A (px)</p>
      <p><input type="number" id="amplitudeXInput" min="1" max="400" value="100"></p>
      <p><input type="range" id="amplitudeXSlider" min="1" max="400" step="1" value="100"></p>
      <p>B (px)</p>
      <p><input type="number" id="amplitudeYInput" min="1" max="400" value="100"></p>
      <p><input type="range" id="amplitudeYSlider" min="1" max="400" step="1" value="100"></p>
      <p>a</p>
      <p><input type="number" id="frequencyXInput" min="1" max="40" value="6"></p>
      <p><input type="range" id="frequencyXSlider" min="1" max="40" step="1" value="6"></p>
      <p>b</p>
      <p><input type="number" id="frequencyYInput" min="1" max="40" value="7"></p>
      <p><input type="range" id="frequencyYSlider" min="1" max="40" step="1" value="7"></p>
      <p>𝜙 (𝜋 rad)</p>
      <p><input type="number" id="phaseShiftInput" min="0.00" max="2.00" step="0.01" value="0.00"></p>
      <p><input type="range" id="phaseShiftSlider" min="0.00" max="2.00" step="0.01" value="0.00"></p>
      <p>Animate</p>
      <p><input type="checkbox" id="animateCheckbox" checked></p>
    `;
    this.controls.style.cssText = `
      display: flex;
      flex-direction: column;
      justify-content: center;
    `;
    this.bodyDiv.appendChild(this.controls);

    this.footer = document.createElement('footer');
    this.footer.innerHTML = `
      <p>Programación de Aplicaciones Interactivas</p>
      <p>Grado en Ingeniería Informática</p>
    `;
    document.body.appendChild(this.footer);

    this.amplitudeXInput  = document.getElementById('amplitudeXInput')  as HTMLInputElement;
    this.amplitudeYInput  = document.getElementById('amplitudeYInput')  as HTMLInputElement;
    this.frequencyXInput  = document.getElementById('frequencyXInput')  as HTMLInputElement;
    this.frequencyYInput  = document.getElementById('frequencyYInput')  as HTMLInputElement;
    this.phaseShiftInput  = document.getElementById('phaseShiftInput')  as HTMLInputElement;

    this.amplitudeXSlider = document.getElementById('amplitudeXSlider') as HTMLInputElement;
    this.amplitudeYSlider = document.getElementById('amplitudeYSlider') as HTMLInputElement;
    this.frequencyXSlider = document.getElementById('frequencyXSlider') as HTMLInputElement;
    this.frequencyYSlider = document.getElementById('frequencyYSlider') as HTMLInputElement;
    this.phaseShiftSlider = document.getElementById('phaseShiftSlider') as HTMLInputElement;

    this.animateCheckbox = document.getElementById('animateCheckbox') as HTMLInputElement;
    this.animateCheckbox.addEventListener('click', () => this.handleAnimateClick());

    this.resizeCanvases();
    window.addEventListener('resize', () => this.resizeCanvases());
  }

  /** @desc Resizes the canvas to match its CSS size at the current DPR. */
  private resizeCanvases(): void {
    const dpr = window.devicePixelRatio || 1;
    const mainRect = this.canvas.getBoundingClientRect();
    this.canvas.width  = Math.round(mainRect.width  * dpr);
    this.canvas.height = Math.round(mainRect.height * dpr);
  }

  /** @desc Handles the click of the 'animate' checkbox */
  private handleAnimateClick(): void {
    this.isAnimated = !this.isAnimated;
    if (this.onTickCallback) this.onTickCallback();
  }

  /** @desc Returns whether animation is currently active. */
  getIsAnimated = (): boolean => this.isAnimated;

  /**
   * @desc Sets the callback.
   * @param callback - Callback function.
   */
  setOnTickCallback = (callback: () => void): void => { this.onTickCallback = callback; };

  /**
   * @desc Registers a listener on both the slider and the number input for a parameter.
   * @param slider - The range input element.
   * @param numberInput - The number input element.
   * @param callback - Called with the new numeric value whenever either control changes.
   */
  bindParamControl(
    slider: HTMLInputElement,
    numberInput: HTMLInputElement,
    callback: (value: number) => void
  ): void {
    slider.addEventListener('input', () => {
      numberInput.value = slider.value;
      callback(parseFloat(slider.value));
    });
    numberInput.addEventListener('input', () => {
      slider.value = numberInput.value;
      callback(parseFloat(numberInput.value));
    });
  }

  /** @desc Returns all slider/input pairs and their labels so the controller can bind them. */
  getControls() {
    return {
      amplitudeX: { slider: this.amplitudeXSlider, input: this.amplitudeXInput },
      amplitudeY: { slider: this.amplitudeYSlider, input: this.amplitudeYInput },
      frequencyX: { slider: this.frequencyXSlider, input: this.frequencyXInput },
      frequencyY: { slider: this.frequencyYSlider, input: this.frequencyYInput },
      phaseShift: { slider: this.phaseShiftSlider, input: this.phaseShiftInput },
    };
  }

  /**
   * @desc Updates the phase-shift slider and number input to reflect the current animated value.
   * @param animatedPhase - The raw (unbounded) animated phase in 𝜋 radians.
   */
  updatePhaseShiftDisplay(animatedPhase: number): void {
    const wrapped = ((animatedPhase % 2) + 2) % 2;
    const formatted = wrapped.toFixed(2);
    this.phaseShiftSlider.value = formatted;
    this.phaseShiftInput.value = formatted;
  }

  /** @desc Clears the canvas. */
  clearCanvas(): void {
    this.context.save();
    this.context.fillStyle = '#111';
    this.context.fillRect(0, 0, this.canvas.width, this.canvas.height);
    this.context.restore();
  }

  /** @desc Draws a subtle grid on the canvas. */
  drawGrid(): void {
    const { width, height } = this.canvas;
    this.context.strokeStyle = this.GRID_COLOR;
    this.context.lineWidth = 0.25;

    for (let i = width / 2, count = 0; i > 0; i -= 10, count++) {
      if (count % 10 === 0) this.context.lineWidth = 1;
      this.context.beginPath();
      this.context.moveTo(i, 0);
      this.context.lineTo(i, height);
      this.context.stroke();
      if (count % 10 === 0) this.context.lineWidth = 0.25;
    }

    for (let i = width / 2, count = 0; i < width; i += 10, count++) {
      if (count % 10 === 0) this.context.lineWidth = 1;
      this.context.beginPath();
      this.context.moveTo(i, 0);
      this.context.lineTo(i, height);
      this.context.stroke();
      if (count % 10 === 0) this.context.lineWidth = 0.25;
    }

    for (let i = height / 2, count = 0; i > 0; i -= 10, count++) {
      if (count % 10 === 0) this.context.lineWidth = 1;
      this.context.beginPath();
      this.context.moveTo(0, i);
      this.context.lineTo(width, i);
      this.context.stroke();
      if (count % 10 === 0) this.context.lineWidth = 0.25;
    }

    for (let i = height / 2, count = 0; i < height; i += 10, count++) {
      if (count % 10 === 0) this.context.lineWidth = 1;
      this.context.beginPath();
      this.context.moveTo(0, i);
      this.context.lineTo(width, i);
      this.context.stroke();
      if (count % 10 === 0) this.context.lineWidth = 0.25;
    }
  }

  /** @desc Draws the Lissajous curve, translating the origin to the canvas centre. */
  drawCurve(path: Point2D[]): void {
    if (path.length < 2) return;
    this.context.save();
    this.context.translate(this.canvas.width  / 2, this.canvas.height / 2);
    this.context.beginPath();
    this.context.strokeStyle = this.CURVE_COLOR;
    this.context.lineWidth = 1.5;
    this.context.moveTo(path[0].x, path[0].y);
    for (let i = 1; i < path.length; i++) {
      this.context.lineTo(path[i].x, path[i].y);
    }
    this.context.stroke();
    this.context.restore();
  }
}
