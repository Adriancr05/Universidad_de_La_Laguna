/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since May 5 2026
 * @desc HandRenderer - Displays the eight cards in the player's hand.
 * @module HandRenderer
 */

import { GameState } from '../GameState';
import { Card, Rank, Suit } from '../model/Card';

/** @classdesc Renders the player's 8-card hand. */
export class HandRenderer {
  /** File name used for each rank in the card images (numbers keep their value). */
  private static readonly RANK_FILE_NAMES: Partial<Record<Rank, string>> = {
    A: 'ace',
    J: 'jack',
    Q: 'queen',
    K: 'king',
  };

  readonly element: HTMLElement;
  private readonly cardsContainer: HTMLDivElement;
  private onCardClick: ((index: number) => void) | null = null;

  /** @desc Builds the hand display panel. */
  constructor() {
    this.element = document.createElement('div');
    this.element.className = 'box balatro-panel mb-2';

    const heading = document.createElement('p');
    heading.className = 'heading mb-3';
    heading.style.cssText = 'color:#aaa;font-size:0.65rem;';
    heading.textContent = 'YOUR HAND  (click cards to select · max 5)';

    this.cardsContainer = document.createElement('div');
    this.cardsContainer.style.cssText = `
      display: flex;
      flex-wrap: wrap;
      justify-content: center;
      gap: 8px;
      padding-top: 4px;
    `;

    this.element.appendChild(heading);
    this.element.appendChild(this.cardsContainer);
  }

  /**
   * @desc Registers the callback triggered when a card is clicked.
   * @param callback - Receives the 0-based index of the clicked card.
   */
  setOnCardClick(callback: (index: number) => void): void {
    this.onCardClick = callback;
  }

  /**
   * @desc Re-renders every card in the hand from the current game state.
   * @param state - Current game state.
   */
  update(state: GameState): void {
    this.cardsContainer.innerHTML = '';
    state.hand.forEach((card, index) => {
      const isSelected = state.selectedIndices.has(index);
      const cardEl = this.buildCardElement(card, isSelected);
      if (!state.gameOver) {
        cardEl.style.cursor = 'pointer';
        cardEl.addEventListener('click', () => {
          if (this.onCardClick) this.onCardClick(index);
        });
      }
      this.cardsContainer.appendChild(cardEl);
    });
  }

  /**
   * @desc Builds the URL of the image for one card, e.g. "ace_of_spades.png".
   * The images live in public/, which Vite serves from the site root
   * (BASE_URL), both with the dev server and in the production build.
   * @param rank - The rank of the card (e.g. 'A', '10', 'K').
   * @param suit - The suit of the card (e.g. 'spades').
   * @returns URL of the PNG file for the card.
   */
  private static cardImageUrl(rank: Rank, suit: Suit): string {
    const rankName = HandRenderer.RANK_FILE_NAMES[rank] ?? rank;
    return `${import.meta.env.BASE_URL}assets/img/PNG-cards-1.3/${rankName}_of_${suit}.png`;
  }

  /**
   * @desc Constructs the DOM element of one playing card from its image.
   * @param card - The card to display.
   * @param isSelected - Whether the card is currently selected.
   * @returns Card element with the image inside.
   */
  private buildCardElement(card: Card, isSelected: boolean): HTMLDivElement {
    const transform = isSelected ? 'translateY(-14px)' : 'translateY(0)';
    const shadow = isSelected
      ? '0 0 14px 4px #f5c542, 0 6px 12px rgba(0,0,0,0.6)'
      : '2px 4px 6px rgba(0,0,0,0.4)';
    const border = isSelected ? '2px solid #f5c542' : '2px solid #ccc';

    const cardEl = document.createElement('div');
    cardEl.style.cssText = `
      width: 70px;
      height: 102px;
      background: #fff;
      border: ${border};
      border-radius: 6px;
      overflow: hidden;
      transform: ${transform};
      box-shadow: ${shadow};
      transition: transform 0.15s, box-shadow 0.15s, border 0.15s;
      user-select: none;
    `;

    const image = document.createElement('img');
    image.src = HandRenderer.cardImageUrl(card.rank, card.suit);
    image.alt = card.toString();
    image.draggable = false;
    image.style.cssText = `
      display: block;
      width: 100%;
      height: 100%;
      object-fit: contain;
    `;

    cardEl.appendChild(image);
    return cardEl;
  }
}
