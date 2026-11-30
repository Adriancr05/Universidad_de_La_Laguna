/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since May 5 2026
 * @desc Card - Represents a single playing card from the standard 52-card deck.
 * @module Card
 */

export type Suit = 'spades' | 'hearts' | 'diamonds' | 'clubs';
export type Rank = 'A' | '2' | '3' | '4' | '5' | '6' | '7' | '8' | '9' | '10' | 'J' | 'Q' | 'K';

/** @classdesc Represents one card of the standard French 52-card deck. */
export class Card {
  private static readonly SUIT_SYMBOLS: Record<Suit, string> = {
    spades: '♠',
    hearts: '♥',
    diamonds: '♦',
    clubs: '♣',
  };

  private static readonly RANK_CHIP_VALUES: Record<Rank, number> = {
    A: 11, '2': 2, '3': 3, '4': 4, '5': 5,
    '6': 6, '7': 7, '8': 8, '9': 9, '10': 10,
    J: 10, Q: 10, K: 10,
  };

  private static readonly RANK_ORDER: Record<Rank, number> = {
    A: 14, '2': 2, '3': 3, '4': 4, '5': 5,
    '6': 6, '7': 7, '8': 8, '9': 9, '10': 10,
    J: 11, Q: 12, K: 13,
  };

  /**
   * @desc Creates a new Card.
   * @param suit - The suit of the card.
   * @param rank - The rank of the card.
   */
  constructor(
    public readonly suit: Suit,
    public readonly rank: Rank,
  ) {}

  // Getters
  getChipValue(): number { return Card.RANK_CHIP_VALUES[this.rank]; }
  getRank(): number { return Card.RANK_ORDER[this.rank]; }
  getSuit(): string { return Card.SUIT_SYMBOLS[this.suit]; }
  isRed(): boolean { return this.suit === 'hearts' || this.suit === 'diamonds'; }

  /**
   * @desc Returns a compact string representation, e.g. "A♠" or "10♥".
   * @returns Rank followed by suit symbol.
   */
  toString(): string {
    return `${this.rank}${this.getSuit()}`;
  }
}
