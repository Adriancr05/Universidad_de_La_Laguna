/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Apr 14 2026
 * @desc Axes and grid renderer
 */

/** @classdesc Draws the coordinate axes, tick marks, labels and background grid */
export class AxesRenderer {
  private static readonly MARGIN_LEFT = 60;
  private static readonly MARGIN_BOTTOM = 40;

  /**
   * @desc Returns a "nice" tick interval based on available pixels
   * @param scale px per metre
   * @param pixels available canvas pixels along the axis
   */
  private niceTickInterval(scale: number, pixels: number): number {
    const maxMeters = pixels / scale;
    const targetTickCount = 8;
    const rawInterval = maxMeters / targetTickCount;
    const magnitude = Math.pow(10, Math.floor(Math.log10(rawInterval)));
    const nice = [1, 2, 2.5, 5, 10];
    for (const number of nice) {
      if (number * magnitude >= rawInterval) return number * magnitude;
    }
    return 10 * magnitude;
  }

  /**
   * @desc Draws the faint background grid lines
   * @param context 2-D rendering context
   * @param width CSS width of the canvas
   * @param height CSS height of the canvas
   * @param scale px per metre
   */
  private drawGrid(
    context: CanvasRenderingContext2D,
    width: number,
    height: number,
    scale: number
  ): void {
    const tickM = this.niceTickInterval(scale, width);
    context.save();
    context.strokeStyle = '#222';
    context.lineWidth = 1;

    for (let m = 0; ; m += tickM) {
      const px = AxesRenderer.MARGIN_LEFT + m * scale;
      if (px > width) break;
      context.beginPath();
      context.moveTo(px, 0);
      context.lineTo(px, height - AxesRenderer.MARGIN_BOTTOM);
      context.stroke();
    }

    for (let m = 0; ; m += tickM) {
      const py = height - AxesRenderer.MARGIN_BOTTOM - m * scale;
      if (py < 0) break;
      context.beginPath();
      context.moveTo(AxesRenderer.MARGIN_LEFT, py);
      context.lineTo(width, py);
      context.stroke();
    }

    context.restore();
  }

  /**
   * @desc Draws the X and Y axis lines
   * @param context 2-D rendering context
   * @param width CSS width of the canvas
   * @param height CSS height of the canvas
   */
  private drawAxes(
    context: CanvasRenderingContext2D,
    width: number,
    height: number
  ): void {
    context.save();
    context.strokeStyle = '#66d85e';
    context.lineWidth = 1.5;

    context.beginPath();
    context.moveTo(AxesRenderer.MARGIN_LEFT, height - AxesRenderer.MARGIN_BOTTOM);
    context.lineTo(width - 20, height - AxesRenderer.MARGIN_BOTTOM);
    context.stroke();

    context.beginPath();
    context.moveTo(AxesRenderer.MARGIN_LEFT, height - AxesRenderer.MARGIN_BOTTOM);
    context.lineTo(AxesRenderer.MARGIN_LEFT, 20);
    context.stroke();

    context.restore();
  }

  /**
   * @desc Draws tick marks and numeric labels on both axes
   * @param context 2-D rendering context
   * @param width CSS width of the canvas
   * @param height CSS height of the canvas
   * @param scale px per metre
   */
  private drawTickMarks(
    context: CanvasRenderingContext2D,
    width: number,
    height: number,
    scale: number
  ): void {
    context.save();
    context.strokeStyle = '#66d85e';
    context.lineWidth = 1.5;
    context.font = '11px "Courier New", monospace';
    context.fillStyle = '#ccc';

    const tickIntervalM = this.niceTickInterval(scale, width - AxesRenderer.MARGIN_LEFT - 40);
    for (let m = 0; ; m += tickIntervalM) {
      const px = AxesRenderer.MARGIN_LEFT + m * scale;
      if (px > width - 20) break;
      context.beginPath();
      context.moveTo(px, height - AxesRenderer.MARGIN_BOTTOM);
      context.lineTo(px, height - AxesRenderer.MARGIN_BOTTOM + 5);
      context.stroke();
      context.fillText(String(m), px - 10, height - AxesRenderer.MARGIN_BOTTOM + 16);
    }

    const tickIntervalMY = this.niceTickInterval(scale, height - AxesRenderer.MARGIN_BOTTOM - 20);
    for (let m = 0; ; m += tickIntervalMY) {
      const py = height - AxesRenderer.MARGIN_BOTTOM - m * scale;
      if (py < 20) break;
      context.beginPath();
      context.moveTo(AxesRenderer.MARGIN_LEFT - 5, py);
      context.lineTo(AxesRenderer.MARGIN_LEFT, py);
      context.stroke();
      context.fillText(String(m), 30, py + 4);
    }

    context.restore();
  }

  /**
   * @desc Draws axis labels ("x (m)" and "y (m)")
   * @param context 2-D rendering context
   * @param width CSS width of the canvas
   * @param height CSS height of the canvas
   */
  private drawAxisLabels(
    context: CanvasRenderingContext2D,
    width: number,
    height: number
  ): void {
    context.save();
    context.font = '12px "Courier New", monospace';
    context.fillStyle = '#ccc';
    
    context.fillText('x (m)', width / 2, height - 8);
    
    context.save();
    context.translate(12, height / 2);
    context.rotate(-Math.PI / 2);
    context.fillText('y (m)', 0, 8);
    context.restore();
    
    context.restore();
  }

  /**
   * @desc Draws complete axes system (lines, ticks, and labels)
   * @param context 2-D rendering context
   * @param width CSS width of the canvas
   * @param height CSS height of the canvas
   * @param scale px per metre
   */
  render(
    context: CanvasRenderingContext2D,
    width: number,
    height: number,
    scale: number
  ): void {
    this.drawGrid(context, width, height, scale);
    this.drawAxes(context, width, height);
    this.drawTickMarks(context, width, height, scale);
    this.drawAxisLabels(context, width, height);
  }
}
