/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since May 5 2026
 * @desc Deck - Manages a standard 52-card shuffled deck.
 * @module Deck
 */

import { Card, Suit, Rank } from './Card.js';

/**
 * @classdesc Manages a standard shuffled 52-card deck.
 * Cards are dealt from the top and are removed permanently (no reshuffling).
 */
export class Deck {
  private readonly SUITS: Suit[] = ['spades', 'hearts', 'diamonds', 'clubs'];
  private readonly RANKS: Rank[] = ['A', '2', '3', '4', '5', '6', '7', '8', '9', '10', 'J', 'Q', 'K'];

  private cards: Card[];

  /** @desc Builds a complete 52-card deck and shuffles it immediately. */
  constructor() {
    this.cards = [];
    for (const suit of this.SUITS) {
      for (const rank of this.RANKS) {
        this.cards.push(new Card(suit, rank));
      }
    }
    this.shuffle();
  }

  getRemaining(): number { return this.cards.length; }

  /** @desc Shuffles the remaining cards in place using the Fisher-Yates algorithm. */
  shuffle(): void {
    for (let i = this.cards.length - 1; i > 0; i--) {
      const j = Math.floor(Math.random() * (i + 1));
      const temp = this.cards[i];
      this.cards[i] = this.cards[j];
      this.cards[j] = temp;
    }
  }

  /**
   * @desc Deals up to `count` cards from the top of the deck.
   * @param count - Maximum number of cards to deal.
   * @returns Array of dealt Card objects (length may be less than count).
   */
  deal(count: number): Card[] {
    const n = Math.min(count, this.cards.length);
    return this.cards.splice(0, n);
  }
}
