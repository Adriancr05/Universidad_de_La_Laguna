/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since May 5 2026
 * @desc HeaderRenderer - Level, Money, Round and Deck remaining info bar.
 * @module HeaderRenderer
 */

import { GameState } from '../GameState';

/** @classdesc Renders the top statistics bar. */
export class HeaderRenderer {
  readonly element: HTMLElement;
  private readonly deckLabel: HTMLSpanElement;

  /** @desc Builds the header navigation bar using Bulma level component. */
  constructor() {
    this.element = document.createElement('nav');
    this.element.className = 'level balatro-header px-5 py-2 mb-2';

    const left = document.createElement('div');
    left.className = 'level-left';

    const staticTags: { label: string; value: string; cls: string }[] = [
      { label: 'LEVEL',  value: 'Small Blind', cls: 'is-warning' },
      { label: 'MONEY',  value: '$4',          cls: 'is-success' },
      { label: 'ROUND',  value: '1',           cls: 'is-info'    },
    ];

    for (const { label, value, cls } of staticTags) {
      const item = document.createElement('div');
      item.className = 'level-item has-text-centered';
      item.innerHTML = `
        <div>
          <p class="heading mb-0" style="color:#aaa;font-size:0.6rem;">${label}</p>
          <span class="tag ${cls} is-light is-medium">${value}</span>
        </div>
      `;
      left.appendChild(item);
    }

    const right = document.createElement('div');
    right.className = 'level-right';

    const deckItem = document.createElement('div');
    deckItem.className = 'level-item';

    const deckWrap = document.createElement('div');
    deckWrap.className = 'has-text-right';

    const deckHeading = document.createElement('p');
    deckHeading.className = 'heading mb-0';
    deckHeading.style.color = '#aaa';
    deckHeading.style.fontSize = '0.6rem';
    deckHeading.textContent = 'DECK';

    this.deckLabel = document.createElement('span');
    this.deckLabel.className = 'tag is-dark is-medium';
    this.deckLabel.style.fontFamily = 'monospace';

    deckWrap.appendChild(deckHeading);
    deckWrap.appendChild(this.deckLabel);
    deckItem.appendChild(deckWrap);
    right.appendChild(deckItem);

    this.element.appendChild(left);
    this.element.appendChild(right);
  }

  /**
   * @desc Refreshes the deck remaining count displayed on the right side.
   * @param state - Current game state containing deckRemaining.
   */
  update(state: GameState): void {
    this.deckLabel.textContent = `${state.deckRemaining} / 52`;
  }
}
