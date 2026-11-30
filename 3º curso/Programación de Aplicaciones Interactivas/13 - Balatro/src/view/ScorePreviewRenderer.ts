/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since May 5 2026
 * @desc ScorePreviewRenderer - Live score preview for the current card selection.
 * @module ScorePreviewRenderer
 */

import { GameState } from '../GameState';
import { HandEvaluator } from '../model/HandEvaluator.js';

/** @classdesc Renders the live score preview panel. */
export class ScorePreviewRenderer {
  readonly element: HTMLElement;
  private readonly handTypeEl: HTMLSpanElement;
  private readonly chipsEl: HTMLSpanElement;
  private readonly multEl: HTMLSpanElement;
  private readonly totalEl: HTMLSpanElement;

  /** @desc Builds the score preview panel using Bulma tags. */
  constructor() {
    this.element = document.createElement('div');
    this.element.className = 'box balatro-panel mb-2';

    const heading = document.createElement('p');
    heading.className = 'heading mb-3';
    heading.style.cssText = 'color:#aaa;font-size:0.65rem;';
    heading.textContent = 'SCORE PREVIEW';

    const row = document.createElement('div');
    row.className = 'is-flex is-align-items-center is-flex-wrap-wrap';
    row.style.gap = '8px';

    this.handTypeEl = document.createElement('span');
    this.handTypeEl.className = 'tag is-link is-medium';
    this.handTypeEl.style.fontWeight = 'bold';
    this.handTypeEl.textContent = '—';

    const formula = document.createElement('div');
    formula.className = 'is-flex is-align-items-center ml-auto';
    formula.style.gap = '6px';

    this.chipsEl = document.createElement('span');
    this.chipsEl.className = 'tag is-warning is-medium';
    this.chipsEl.title = 'Chips (base + cards)';
    this.chipsEl.textContent = '0';

    const xSign = document.createElement('span');
    xSign.style.color = '#bbb';
    xSign.textContent = '×';

    this.multEl = document.createElement('span');
    this.multEl.className = 'tag is-danger is-medium';
    this.multEl.title = 'Multiplier';
    this.multEl.textContent = '0';

    const eqSign = document.createElement('span');
    eqSign.style.color = '#bbb';
    eqSign.textContent = '=';

    this.totalEl = document.createElement('span');
    this.totalEl.className = 'tag is-success is-large';
    this.totalEl.style.fontWeight = 'bold';
    this.totalEl.title = 'Total chips this play';
    this.totalEl.textContent = '0';

    formula.appendChild(this.chipsEl);
    formula.appendChild(xSign);
    formula.appendChild(this.multEl);
    formula.appendChild(eqSign);
    formula.appendChild(this.totalEl);

    row.appendChild(this.handTypeEl);
    row.appendChild(formula);

    this.element.appendChild(heading);
    this.element.appendChild(row);
  }

  /**
   * @desc Recomputes and displays the score preview for the current card selection.
   * @param state - Current game state containing selectedIndices and currentPreview.
   */
  update(state: GameState): void {
    const selected = [...state.selectedIndices]
      .sort((cardA, cardB) => cardA - cardB)
      .map((index) => state.hand[index]);

    if (selected.length === 0 || !state.currentPreview) {
      this.handTypeEl.textContent = '—';
      this.chipsEl.textContent = '0';
      this.multEl.textContent = '0';
      this.totalEl.textContent = '0';
      return;
    }

    const preview = state.currentPreview;
    const cardChips = selected.reduce((sum, card) => sum + card.getChipValue(), 0);
    const totalChips = preview.baseChips + cardChips;
    const total = HandEvaluator.calculateScore(preview, selected);

    this.handTypeEl.textContent = preview.type;
    this.chipsEl.textContent = totalChips.toString();
    this.multEl.textContent = preview.multiplier.toString();
    this.totalEl.textContent = total.toString();
  }
}
