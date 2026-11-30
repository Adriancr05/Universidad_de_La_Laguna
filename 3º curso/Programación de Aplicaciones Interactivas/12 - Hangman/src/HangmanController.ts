/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Apr 27 2026
 * @desc Controller - Coordinates interaction between model and view.
 * Handles user input and keeps model and view in sync.
 */

import { HangmanView } from './HangmanView.js';
import { HangmanModel } from './HangmanModel.js';

/** @classdesc Controller class for the Hangman game. */
export class HangmanController {
  private readonly view: HangmanView = new HangmanView();
  private readonly model: HangmanModel = new HangmanModel();

  /** @desc Creates a new HangmanController and wires the view callbacks. */
  constructor() {
    this.view.setOnLetterGuess((letter) => this.handleGuess(letter));
    this.view.setOnNewGame(() => this.handleNewGame());
    this.render();
  }

  /** @desc Renders the current model state into the view. */
  private render(): void {
    this.view.drawHangman(this.model.getWrongGuesses());
    this.view.renderWord(this.model.getRevealedWord());
  }

  /**
   * @desc Handles a letter guess from the view.
   * @param letter - The letter the player clicked (normalized A-Z or Ñ).
   */
  private handleGuess(letter: string): void {
    const result = this.model.guess(letter);
    const correct = result === 'correct' || result === 'won';
    if (result !== 'already-guessed') {
      this.view.markLetter(letter, correct);
    }
    this.render();
    if (result === 'won') {
      this.view.showMessage('¡Has ganado! 🎉', '#2a9d2a');
    } else if (result === 'lost') {
      this.view.showMessage(`Has perdido. Era: ${this.model.getSecretWord()}`, '#c0392b');
    }
  }

  /** @desc Handles the new game request from the view. */
  private handleNewGame(): void {
    this.view.resetLetters();
    this.view.clearMessage();
    this.render();
  }
}
