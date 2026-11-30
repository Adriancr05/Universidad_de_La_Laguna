/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since May 5 2026
 * @desc BalatroView - Assembles all sub-renderers into the full Balatro game layout.
 * @module BalatroView
 */

import { GameState } from '../GameState.js';
import { HandRenderer } from './HandRenderer.js';
import { ScoreRenderer } from './ScoreRenderer.js';
import { HeaderRenderer } from './HeaderRenderer.js';
import { JokersRenderer } from './JokersRenderer.js';
import { ControlsRenderer } from './ControlsRenderer.js';
import { ScorePreviewRenderer } from './ScorePreviewRenderer.js';

/** @classdesc Main view for the Balatro game. */
export class BalatroView {
  private readonly header: HeaderRenderer = new HeaderRenderer();
  private readonly jokers: JokersRenderer = new JokersRenderer();
  private readonly score: ScoreRenderer = new ScoreRenderer();
  private readonly hand: HandRenderer = new HandRenderer();
  private readonly preview: ScorePreviewRenderer = new ScorePreviewRenderer();
  private readonly controls: ControlsRenderer = new ControlsRenderer();

  /**
   * @desc Builds the entire page DOM tree and instantiates all six sub-renderers.
   * The <body> element is intentionally left empty in the HTML file;
   * all content is injected here programmatically.
   */
  constructor() {
    document.documentElement.style.cssText = `
      height: 100%;
      margin: 0;
      padding: 0;
    `;
    document.body.className = 'balatro-bg';

    // Application wrapper
    const app = document.createElement('div');
    app.style.cssText = `
      max-width: 980px;
      width: 100%;
      margin: 0 auto;
      padding: 0.5rem 0.75rem 1rem;
    `;

    // Header
    const header = document.createElement('header');
    header.innerHTML = `
      <h1>Balatro</h1>
      <a href="${import.meta.env.BASE_URL}">⌂ Home</a>
    `;
    app.appendChild(header);

    // Game header
    app.appendChild(this.header.element);

    // Main area
    const columns = document.createElement('div');
    columns.className = 'columns mt-0';

    const leftCol = document.createElement('div');
    leftCol.className = 'column is-3';
    leftCol.appendChild(this.jokers.element);

    const rightCol = document.createElement('div');
    rightCol.className = 'column';
    rightCol.appendChild(this.score.element);
    rightCol.appendChild(this.hand.element);
    rightCol.appendChild(this.preview.element);
    rightCol.appendChild(this.controls.element);

    columns.appendChild(leftCol);
    columns.appendChild(rightCol);
    app.appendChild(columns);

    // Footer
    const footer = document.createElement('footer');
    footer.innerHTML = `
      <p>Programación de Aplicaciones Interactivas</p>
      <p>Grado en Ingeniería Informática</p>
    `;
    app.appendChild(footer);

    document.body.appendChild(app);
  }

  /**
   * @desc Registers the callback for when the player clicks Play Hand.
   * @param callback - No-argument callback.
   */
  setOnPlayHand(callback: () => void): void { this.controls.setOnPlayHand(callback); }

  /**
   * @desc Registers the callback for when the player clicks Discard.
   * @param callback - No-argument callback.
   */
  setOnDiscard(callback: () => void): void { this.controls.setOnDiscard(callback); }

  /**
   * @desc Registers the callback for when the player clicks New Game.
   * @param callback - No-argument callback.
   */
  setOnNewGame(callback: () => void): void { this.controls.setOnNewGame(callback); }

  /**
   * @desc Registers the callback for when the player clicks Sort Hand.
   * @param callback - No-argument callback.
   */
  setOnSortHand(callback: () => void): void { this.controls.setOnSortHand(callback); }

  /**
   * @desc Registers the callback for when the player clicks a card in their hand.
   * @param callback - Callback receiving the 0-based index of the clicked card.
   */
  setOnCardClick(callback: (index: number) => void): void { this.hand.setOnCardClick(callback); }

  /**
   * @desc Distributes the latest game state to every sub-renderer.
   * @param state - Immutable game state snapshot from the model.
   */
  update(state: GameState): void {
    this.header.update(state);
    this.score.update(state);
    this.hand.update(state);
    this.preview.update(state);
    this.controls.update(state);
  }
}
