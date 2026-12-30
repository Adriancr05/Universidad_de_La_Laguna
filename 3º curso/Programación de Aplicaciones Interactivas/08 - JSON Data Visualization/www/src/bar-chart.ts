/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Mar 24 2026
 * @desc Bar Chart
 */

const CANVAS_WIDTH: number = 1050;  // Canvas width
const CANVAS_HEIGHT: number = 520;  // Canvas height

/**
 * Represents a single data point for the bar chart.
 */
export interface ChartDataPoint {
  label: string;            // Label shown on the X axis
  value: number;            // Numeric value
  subtitle?: string;        // Optional subtitle shown below the label
}

/**
 * Configuration options for the BarChart.
 */
export interface BarChartOptions {
  title: string;            // Chart title
  yAxisLabel: string;       // Y-axis label
  barColor: string;         // Bar fill color (CSS color string)
  accentColor: string;      // Bar highlight/accent color
  backgroundColor: string;  // Background color
  textColor: string;        // Text color
  gridColor: string;        // Grid line color
}

/**
 * Encapsulates all logic needed to draw a bar chart on an HTML Canvas element.
 * @example
 * ```typescript
 * const chart = new BarChart(canvas, data, options);
 * chart.draw();
 * ```
 */
export class BarChart {
  private readonly canvas: HTMLCanvasElement = document.createElement('canvas') as HTMLCanvasElement;
  private readonly context: CanvasRenderingContext2D = this.canvas.getContext('2d')!;
  private readonly MARGIN_TOP = 80;
  private readonly MARGIN_RIGHT = 40;
  private readonly MARGIN_BOTTOM = 110;
  private readonly MARGIN_LEFT = 80;

  /**
   * Creates a new BarChart instance.
   * @param {HTMLCanvasElement} canvas - The HTML canvas element to draw on.
   * @param {ChartDataPoint[]} data - Array of data points to visualize.
   * @param {BarChartOptions} options - Visual configuration options.
   */
  constructor(
    private readonly containerElement: HTMLElement,
    private readonly data: ChartDataPoint[],
    private readonly options: BarChartOptions
  ) {
    this.canvas.width = CANVAS_WIDTH;
    this.canvas.height = CANVAS_HEIGHT;
    this.containerElement.appendChild(this.canvas);
  }

  /**
   * Returns the drawable width (canvas width minus horizontal margins).
   * @returns {number} - Drawable width (canvas width minus horizontal margins).
   */
  private get chartWidth(): number {
    return this.canvas.width - this.MARGIN_LEFT - this.MARGIN_RIGHT;
  }

  /**
   * Returns the drawable height (canvas height minus vertical margins).
   * @returns {number} - Drawable height (canvas height minus vertical margins).
   */
  private get chartHeight(): number {
    return this.canvas.height - this.MARGIN_TOP - this.MARGIN_BOTTOM;
  }

  /**
   * Returns the maximum value in the dataset.
   * @returns {number} - Maximum value in the dataset.
   */
  private get maxValue(): number {
    return Math.max(...this.data.map(d => d.value));
  }

  /**
   * Converts a data value to a Y canvas coordinate.
   * @param {number} value - The data value.
   * @returns {number} - Y coordinate on the canvas.
   */
  private valueToY(value: number): number {
    return this.MARGIN_TOP + this.chartHeight - (value / this.maxValue) * this.chartHeight;
  }

  /**
   * Draws the background of the chart area.
   */
  private drawBackground(): void {
    this.context.fillStyle = this.options.backgroundColor;
    this.context.fillRect(0, 0, this.canvas.width, this.canvas.height);
  }

  /**
   * Draws the chart title at the top.
   */
  private drawTitle(): void {
    this.context.fillStyle = this.options.textColor;
    this.context.font = 'bold 22px Georgia, serif';
    this.context.textAlign = 'center';
    this.context.fillText(this.options.title, this.canvas.width / 2, 45);
  }

  /**
   * Draws horizontal grid lines and Y-axis tick labels.
   */
  private drawGridLines(): void {
    const tickCount: number = 5;
    const step: number = this.maxValue / tickCount;

    for (let i = 0; i <= tickCount; i++) {
      const value: number = step * i;
      const yPosition: number = this.valueToY(value);
      const xBeggining: number = this.MARGIN_LEFT;
      const xEnd: number = this.MARGIN_LEFT + this.chartWidth;

      // Grid line
      this.context.strokeStyle = this.options.gridColor;
      this.context.lineWidth = 1;
      this.context.setLineDash([4, 4]);
      this.context.beginPath();
      this.context.moveTo(xBeggining, yPosition);
      this.context.lineTo(xEnd, yPosition);
      this.context.stroke();
      this.context.setLineDash([]);

      // Y tick label
      this.context.fillStyle = this.options.textColor;
      this.context.font = '12px Georgia, serif';
      this.context.textAlign = 'right';
      this.context.fillText(value.toFixed(0), xBeggining - 8, yPosition + 4);
    }
  }

  /**
   * Draws the X and Y axes.
   */
  private drawAxes(): void {
    this.context.strokeStyle = this.options.textColor;
    this.context.lineWidth = 2;
    this.context.setLineDash([]);

    // Y axis
    this.context.beginPath();
    this.context.moveTo(this.MARGIN_LEFT, this.MARGIN_TOP);
    this.context.lineTo(this.MARGIN_LEFT, this.MARGIN_TOP + this.chartHeight);
    this.context.stroke();

    // X axis
    this.context.beginPath();
    this.context.moveTo(this.MARGIN_LEFT, this.MARGIN_TOP + this.chartHeight);
    this.context.lineTo(this.MARGIN_LEFT + this.chartWidth, this.MARGIN_TOP + this.chartHeight);
    this.context.stroke();
  }

  /**
   * Draws the Y-axis label rotated 90 degrees.
   */
  private drawYAxisLabel(): void {
    this.context.save();
    this.context.translate(40, this.MARGIN_TOP + this.chartHeight / 2);
    this.context.rotate(-Math.PI / 2);
    this.context.fillStyle = this.options.textColor;
    this.context.font = '13px Georgia, serif';
    this.context.textAlign = 'center';
    this.context.fillText(this.options.yAxisLabel, 0, 0);
    this.context.restore();
  }

  /**
   * Draws all bars with value labels on top.
   */
  private drawBars(): void {
    const barWidth: number = (this.chartWidth / this.data.length) * 0.6;
    const barSpacing: number = this.chartWidth / this.data.length;

    this.data.forEach((point, index) => {
      const barHeight: number = (point.value / this.maxValue) * this.chartHeight;
      const xPosition: number = this.MARGIN_LEFT + index * barSpacing + (barSpacing - barWidth) / 2;
      const yPosition: number = this.MARGIN_TOP + this.chartHeight - barHeight;

      // Bar
      this.context.fillStyle = this.options.barColor;
      this.context.fillRect(xPosition, yPosition, barWidth, barHeight - 1);

      // Value label on top of bar
      this.context.fillStyle = this.options.textColor;
      this.context.font = 'bold 12px Georgia, serif';
      this.context.textAlign = 'center';
      this.context.fillText(`${point.value}M`, xPosition + barWidth / 2, yPosition - 8);

      // X-axis label (album title) — wrapped to 2 lines
      const labelX: number = xPosition + barWidth / 2;
      const labelY: number = this.MARGIN_TOP + this.chartHeight + 16;
      this.drawWrappedLabel(point.label, labelX, labelY, barSpacing - 4);

      // Subtitle (artist name)
      if (point.subtitle) {
        this.context.fillStyle = this.options.accentColor;
        this.context.font = 'italic 10px Georgia, serif';
        this.context.textAlign = 'center';
        this.context.fillText(point.subtitle, labelX, labelY + 32);
      }
    });
  }

  /**
   * Draws a text label wrapping into at most 2 lines within a given width.
   * @param {string} text - The text to render.
   * @param {number} xPosition - Center X position.
   * @param {number} yPosition - Starting Y position.
   * @param {number} maxWidth - Maximum pixel width before wrapping.
   */
  private drawWrappedLabel(text: string, xPosition: number, yPosition: number, maxWidth: number): void {
    this.context.fillStyle = this.options.textColor;
    this.context.font = '11px Georgia, serif';
    this.context.textAlign = 'center';
    const words = text.split(' ');
    let line1: string = '';
    let line2: string = '';
    let line1Done: boolean = false;
    for (const word of words) {
      const test: string = line1Done ? line2 + (line2 ? ' ' : '') + word : line1 + (line1 ? ' ' : '') + word;
      const measured: number = this.context.measureText(test).width;
      if (measured > maxWidth && !line1Done) {
        line1Done = true;
        line2 = word;
      } else if (line1Done) {
        line2 = test;
      } else {
        line1 = test;
      }
    }
    this.context.fillText(line1, xPosition, yPosition);
    if (line2) this.context.fillText(line2, xPosition, yPosition + 14);
  }

  /**
   * Main public method. Clears the canvas and draws the complete bar chart.
   */
  public draw(): void {
    this.drawBackground();
    this.drawTitle();
    this.drawGridLines();
    this.drawAxes();
    this.drawYAxisLabel();
    this.drawBars();
  }
}
