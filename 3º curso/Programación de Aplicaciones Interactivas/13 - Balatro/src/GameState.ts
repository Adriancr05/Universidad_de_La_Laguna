/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since May 5 2026
 * @desc GameState - Immutable snapshot of the entire game state.
 * @module BalatroModel
 */

import { Card } from './model/Card';
import { HandResult } from './model/HandEvaluator';

/** @desc Immutable snapshot of the entire game state. */
export interface GameState {
  hand: readonly Card[];
  selectedIndices: ReadonlySet<number>;
  score: number;
  target: number;
  handsLeft: number;
  discardsLeft: number;
  deckRemaining: number;
  gameOver: boolean;
  won: boolean;
  lastHandResult: HandResult | null;
  lastPlayScore: number;
  currentPreview: HandResult | null;
}
