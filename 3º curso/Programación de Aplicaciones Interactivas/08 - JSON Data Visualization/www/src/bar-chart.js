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
const CANVAS_WIDTH = 1050; // Canvas width
const CANVAS_HEIGHT = 520; // Canvas height
/**
 * Encapsulates all logic needed to draw a bar chart on an HTML Canvas element.
 * @example
 * ```typescript
 * const chart = new BarChart(canvas, data, options);
 * chart.draw();
 * ```
 */
export class BarChart {
    /**
     * Creates a new BarChart instance.
     * @param {HTMLCanvasElement} canvas - The HTML canvas element to draw on.
     * @param {ChartDataPoint[]} data - Array of data points to visualize.
     * @param {BarChartOptions} options - Visual configuration options.
     */
    constructor(containerElement, data, options) {
        this.containerElement = containerElement;
        this.data = data;
        this.options = options;
        this.canvas = document.createElement('canvas');
        this.context = this.canvas.getContext('2d');
        this.MARGIN_TOP = 80;
        this.MARGIN_RIGHT = 40;
        this.MARGIN_BOTTOM = 110;
        this.MARGIN_LEFT = 80;
        this.canvas.width = CANVAS_WIDTH;
        this.canvas.height = CANVAS_HEIGHT;
        this.containerElement.appendChild(this.canvas);
    }
    /**
     * Returns the drawable width (canvas width minus horizontal margins).
     * @returns {number} - Drawable width (canvas width minus horizontal margins).
     */
    get chartWidth() {
        return this.canvas.width - this.MARGIN_LEFT - this.MARGIN_RIGHT;
    }
    /**
     * Returns the drawable height (canvas height minus vertical margins).
     * @returns {number} - Drawable height (canvas height minus vertical margins).
     */
    get chartHeight() {
        return this.canvas.height - this.MARGIN_TOP - this.MARGIN_BOTTOM;
    }
    /**
     * Returns the maximum value in the dataset.
     * @returns {number} - Maximum value in the dataset.
     */
    get maxValue() {
        return Math.max(...this.data.map(d => d.value));
    }
    /**
     * Converts a data value to a Y canvas coordinate.
     * @param {number} value - The data value.
     * @returns {number} - Y coordinate on the canvas.
     */
    valueToY(value) {
        return this.MARGIN_TOP + this.chartHeight - (value / this.maxValue) * this.chartHeight;
    }
    /**
     * Draws the background of the chart area.
     */
    drawBackground() {
        this.context.fillStyle = this.options.backgroundColor;
        this.context.fillRect(0, 0, this.canvas.width, this.canvas.height);
    }
    /**
     * Draws the chart title at the top.
     */
    drawTitle() {
        this.context.fillStyle = this.options.textColor;
        this.context.font = 'bold 22px Georgia, serif';
        this.context.textAlign = 'center';
        this.context.fillText(this.options.title, this.canvas.width / 2, 45);
    }
    /**
     * Draws horizontal grid lines and Y-axis tick labels.
     */
    drawGridLines() {
        const tickCount = 5;
        const step = this.maxValue / tickCount;
        for (let i = 0; i <= tickCount; i++) {
            const value = step * i;
            const yPosition = this.valueToY(value);
            const xBeggining = this.MARGIN_LEFT;
            const xEnd = this.MARGIN_LEFT + this.chartWidth;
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
    drawAxes() {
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
    drawYAxisLabel() {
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
    drawBars() {
        const barWidth = (this.chartWidth / this.data.length) * 0.6;
        const barSpacing = this.chartWidth / this.data.length;
        this.data.forEach((point, index) => {
            const barHeight = (point.value / this.maxValue) * this.chartHeight;
            const xPosition = this.MARGIN_LEFT + index * barSpacing + (barSpacing - barWidth) / 2;
            const yPosition = this.MARGIN_TOP + this.chartHeight - barHeight;
            // Bar
            this.context.fillStyle = this.options.barColor;
            this.context.fillRect(xPosition, yPosition, barWidth, barHeight - 1);
            // Value label on top of bar
            this.context.fillStyle = this.options.textColor;
            this.context.font = 'bold 12px Georgia, serif';
            this.context.textAlign = 'center';
            this.context.fillText(`${point.value}M`, xPosition + barWidth / 2, yPosition - 8);
            // X-axis label (album title) — wrapped to 2 lines
            const labelX = xPosition + barWidth / 2;
            const labelY = this.MARGIN_TOP + this.chartHeight + 16;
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
    drawWrappedLabel(text, xPosition, yPosition, maxWidth) {
        this.context.fillStyle = this.options.textColor;
        this.context.font = '11px Georgia, serif';
        this.context.textAlign = 'center';
        const words = text.split(' ');
        let line1 = '';
        let line2 = '';
        let line1Done = false;
        for (const word of words) {
            const test = line1Done ? line2 + (line2 ? ' ' : '') + word : line1 + (line1 ? ' ' : '') + word;
            const measured = this.context.measureText(test).width;
            if (measured > maxWidth && !line1Done) {
                line1Done = true;
                line2 = word;
            }
            else if (line1Done) {
                line2 = test;
            }
            else {
                line1 = test;
            }
        }
        this.context.fillText(line1, xPosition, yPosition);
        if (line2)
            this.context.fillText(line2, xPosition, yPosition + 14);
    }
    /**
     * Main public method. Clears the canvas and draws the complete bar chart.
     */
    draw() {
        this.drawBackground();
        this.drawTitle();
        this.drawGridLines();
        this.drawAxes();
        this.drawYAxisLabel();
        this.drawBars();
    }
}
