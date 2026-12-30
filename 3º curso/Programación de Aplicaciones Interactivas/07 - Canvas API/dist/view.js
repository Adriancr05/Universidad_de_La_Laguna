/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Mar 17 2026
 * @desc View
 */
'use strict';
import { Rectangle } from './rectangle.js';
import { Square } from './square.js';
import { Triangle } from './triangle.js';
import { Circle } from './circle.js';
/**
 * Manages the canvas and the collection of shapes to be rendered.
 * Creates a single shared canvas, generates random shapes based on user input,
 * and renders them all onto that canvas.
 */
export class View {
    /**
     * Creates a new View, appending a full-screen canvas to the given container.
     * @param {HTMLElement} containerElement - The HTML element to which the canvas will be appended.
     */
    constructor(containerElement) {
        this.containerElement = containerElement;
        this.shapes = [];
        this.canvas = document.createElement('canvas');
        this.canvas.width = window.innerWidth;
        this.canvas.height = window.innerHeight;
        this.containerElement.appendChild(this.canvas);
        this.context = this.canvas.getContext('2d');
    }
    /**
     * Generates and renders a given number of random shapes.
     * @param {number} numShapes - The number of shapes to generate. Must be a positive integer.
     */
    generate(numShapes) {
        this.shapes = [];
        this.context.clearRect(0, 0, this.canvas.width, this.canvas.height);
        for (let i = 0; i < numShapes; i++) {
            const shapeType = Math.floor(Math.random() * 4);
            const args = [this.context, this.canvas.width, this.canvas.height];
            switch (shapeType) {
                case 0:
                    this.shapes.push(new Rectangle(...args));
                    break;
                case 1:
                    this.shapes.push(new Square(...args));
                    break;
                case 2:
                    this.shapes.push(new Triangle(...args));
                    break;
                case 3:
                    this.shapes.push(new Circle(...args));
                    break;
            }
        }
        this.render();
    }
    /**
     * Draws all shapes in the current collection onto the canvas.
     */
    render() {
        for (const shape of this.shapes) {
            shape.draw();
        }
    }
}
const view = new View(document.body);
const button = document.getElementById('generate-btn');
const input = document.getElementById('num-shapes');
button.addEventListener('click', () => {
    const numShapes = Number(input.value);
    if (Number.isNaN(numShapes) || numShapes <= 0) {
        alert('Please enter a positive number.');
        return;
    }
    view.generate(numShapes);
});
