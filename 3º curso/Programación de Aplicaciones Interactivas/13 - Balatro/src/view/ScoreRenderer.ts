/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since May 5 2026
 * @desc ScoreRenderer - Blind objective and accumulated score progress.
 * @module ScoreRenderer
 */

import { GameState } from '../GameState';

/** @classdesc Renders the score objective section. */
export class ScoreRenderer {
  readonly element: HTMLElement;
  private readonly currentScoreEl: HTMLSpanElement;
  private readonly targetScoreEl: HTMLSpanElement;
  private readonly progressBar: HTMLProgressElement;

  /** @desc Builds the score objective panel using Bulma box and progress components. */
  constructor() {
    this.element = document.createElement('div');
    this.element.className = 'box balatro-panel mb-2';

    // Header row: label left, blind tag right
    const header = document.createElement('div');
    header.className = 'level mb-2';
    header.innerHTML = `
      <div class="level-left">
        <span class="heading mb-0" style="color:#aaa;font-size:0.65rem;">SCORE REQUIRED</span>
      </div>
      <div class="level-right">
        <span class="tag is-warning is-light">Small Blind</span>
      </div>
    `;

    // Score row: current / target
    const scoreRow = document.createElement('div');
    scoreRow.className = 'is-flex is-align-items-baseline mb-2';
    scoreRow.style.gap = '0.4rem';

    this.currentScoreEl = document.createElement('span');
    this.currentScoreEl.className = 'title is-3 mb-0';
    this.currentScoreEl.style.color = '#f5c542';
    this.currentScoreEl.textContent = '0';

    const separator = document.createElement('span');
    separator.className = 'title is-5 mb-0';
    separator.style.color = '#666';
    separator.textContent = '/';

    this.targetScoreEl = document.createElement('span');
    this.targetScoreEl.className = 'title is-5 mb-0';
    this.targetScoreEl.style.color = '#aaa';

    scoreRow.appendChild(this.currentScoreEl);
    scoreRow.appendChild(separator);
    scoreRow.appendChild(this.targetScoreEl);

    // Progress bar
    this.progressBar = document.createElement('progress');
    this.progressBar.className = 'progress is-warning is-small mb-0';
    this.progressBar.max = 100;
    this.progressBar.value = 0;

    this.element.appendChild(header);
    this.element.appendChild(scoreRow);
    this.element.appendChild(this.progressBar);
  }

  /**
   * @desc Refreshes the score display and progress bar from the current game state.
   * @param state - Current game state.
   */
  update(state: GameState): void {
    this.currentScoreEl.textContent = state.score.toString();
    this.targetScoreEl.textContent = state.target.toString();
    const pct = Math.min(100, Math.round((state.score / state.target) * 100));
    this.progressBar.value = pct;
    if (state.score >= state.target) {
      this.progressBar.className = 'progress is-success is-small mb-0';
    } else {
      this.progressBar.className = 'progress is-warning is-small mb-0';
    }
  }
}
