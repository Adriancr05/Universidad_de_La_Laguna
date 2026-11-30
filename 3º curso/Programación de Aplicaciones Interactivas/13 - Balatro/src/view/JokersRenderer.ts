/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since May 5 2026
 * @desc JokersRenderer - Empty Jokers panel placeholder.
 * @module JokersRenderer
 */

/** @classdesc Renders the Jokers panel. */
export class JokersRenderer {
  readonly element: HTMLElement;

  /** @desc Builds the empty jokers panel using a Bulma box. */
  constructor() {
    this.element = document.createElement('div');
    this.element.className = 'box balatro-panel';
    this.element.style.minHeight = '200px';

    const heading = document.createElement('p');
    heading.className = 'heading has-text-centered mb-4';
    heading.style.color = '#aaa';
    heading.style.fontSize = '0.65rem';
    heading.textContent = 'JOKERS';

    const empty = document.createElement('div');
    empty.className = 'has-text-centered';
    empty.style.cssText = `
      color: #4a4a6a;
      font-size: 2.5rem;
      padding-top: 1.5rem;
    `;
    empty.textContent = '🃏';

    const label = document.createElement('p');
    label.style.cssText = `
      color:#555;
      font-size:0.75rem;
      margin-top:0.5rem;
    `;
    label.className = 'has-text-centered';
    label.textContent = 'No jokers';

    this.element.appendChild(heading);
    this.element.appendChild(empty);
    this.element.appendChild(label);
  }
}
