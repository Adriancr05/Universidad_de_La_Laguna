/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since May 5 2026
 * @desc ControlsRenderer - Action buttons, counters and result messages.
 * @module ControlsRenderer
 */

import { GameState } from '../GameState';

/** @classdesc Renders the game control panel. */
export class ControlsRenderer {
  readonly element: HTMLElement;

  private readonly playBtn: HTMLButtonElement;
  private readonly discardBtn: HTMLButtonElement;
  private readonly sortBtn: HTMLButtonElement;
  private readonly newGameBtn: HTMLButtonElement;
  private readonly handsCountEl: HTMLSpanElement;
  private readonly discardsCountEl: HTMLSpanElement;
  private readonly lastHandEl: HTMLSpanElement;
  private readonly messageEl: HTMLParagraphElement;

  private onPlayHand: (() => void) | null = null;
  private onDiscard: (() => void) | null = null;
  private onNewGame: (() => void) | null = null;
  private onSortHand: (() => void) | null = null;

  /** @desc Builds the controls panel with Bulma button and tag components. */
  constructor() {
    this.element = document.createElement('div');
    this.element.className = 'box balatro-panel';

    // Counters row
    const counters = document.createElement('div');
    counters.className = 'is-flex is-justify-content-space-between mb-3 is-flex-wrap-wrap';
    counters.style.gap = '6px';

    this.handsCountEl = document.createElement('span');
    this.handsCountEl.className = 'tag is-info is-light is-medium';

    this.lastHandEl = document.createElement('span');
    this.lastHandEl.className = 'tag is-link is-light is-medium';
    this.lastHandEl.textContent = 'Last: —';

    this.discardsCountEl = document.createElement('span');
    this.discardsCountEl.className = 'tag is-warning is-light is-medium';

    counters.appendChild(this.handsCountEl);
    counters.appendChild(this.lastHandEl);
    counters.appendChild(this.discardsCountEl);

    // Buttons row
    const buttons = document.createElement('div');
    buttons.className = 'buttons is-centered';

    this.playBtn = this.makeButton('Play Hand', 'is-success');
    this.discardBtn = this.makeButton('Discard', 'is-warning');
    this.sortBtn = this.makeButton('Sort Hand', 'is-info is-light');
    const handInfoBtn = this.makeButton('Hand Info', 'is-light');
    this.newGameBtn = this.makeButton('New Game', 'is-danger is-light');

    // Hand Info has no effect per specification
    handInfoBtn.disabled = true;
    handInfoBtn.title = 'Not implemented in this version';

    this.playBtn.addEventListener('click', () => { if (this.onPlayHand) this.onPlayHand(); });
    this.discardBtn.addEventListener('click', () => { if (this.onDiscard) this.onDiscard(); });
    this.sortBtn.addEventListener('click', () => { if (this.onSortHand) this.onSortHand(); });
    this.newGameBtn.addEventListener('click', () => { if (this.onNewGame) this.onNewGame(); });

    buttons.appendChild(this.playBtn);
    buttons.appendChild(this.discardBtn);
    buttons.appendChild(this.sortBtn);
    buttons.appendChild(handInfoBtn);
    buttons.appendChild(this.newGameBtn);

    // Result message
    this.messageEl = document.createElement('p');
    this.messageEl.className = 'has-text-centered mt-2';
    this.messageEl.style.cssText = `
      min-height: 1.6rem;
      font-weight: bold;
      font-size: 1.05rem;
    `;

    this.element.appendChild(counters);
    this.element.appendChild(buttons);
    this.element.appendChild(this.messageEl);
  }

  // Callbacks setters
  setOnPlayHand(callback: () => void): void { this.onPlayHand = callback; }
  setOnDiscard(callback: () => void): void { this.onDiscard = callback; }
  setOnNewGame(callback: () => void): void { this.onNewGame = callback; }
  setOnSortHand(callback: () => void): void { this.onSortHand = callback; }

  /**
   * @desc Updates all button enabled states, counter labels and result message.
   * @param state - Current game state.
   */
  update(state: GameState): void {
    this.handsCountEl.textContent = `Hands: ${state.handsLeft}`;
    this.discardsCountEl.textContent = `Discards: ${state.discardsLeft}`;

    const hasSelection = state.selectedIndices.size > 0;

    this.playBtn.disabled = state.gameOver || !hasSelection || state.handsLeft <= 0;
    this.discardBtn.disabled = state.gameOver || !hasSelection || state.discardsLeft <= 0;
    this.sortBtn.disabled = state.gameOver;

    if (state.lastHandResult) {
      this.lastHandEl.textContent = `Last: ${state.lastHandResult.type} (+${state.lastPlayScore})`;
    } else {
      this.lastHandEl.textContent = 'Last: —';
    }

    if (state.gameOver) {
      if (state.won) {
        this.messageEl.textContent = 'You cleared the Small Blind!';
        this.messageEl.style.color = '#23d160';
      } else {
        this.messageEl.textContent = 'No hands left — game over!';
        this.messageEl.style.color = '#ff3860';
      }
    } else {
      this.messageEl.textContent = '';
    }
  }

  /**
   * @desc Factory helper that creates a Bulma-styled button element.
   * @param text - Visible button label.
   * @param colorClass - One or more Bulma modifier classes (e.g. 'is-success').
   * @returns Configured HTMLButtonElement.
   */
  private makeButton(text: string, colorClass: string): HTMLButtonElement {
    const btn = document.createElement('button');
    btn.className = `button ${colorClass} is-small`;
    btn.textContent = text;
    return btn;
  }
}
