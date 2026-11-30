/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since May 5 2026
 * @desc BalatroController - Wires the BalatroModel and BalatroView.
 * @module BalatroController
 */

import { BalatroView }  from '../view/BalatroView.js';
import { BalatroModel } from '../model/BalatroModel.js';

/** @classdesc Controller for the Balatro game. */
export class BalatroController {
  private readonly model: BalatroModel = new BalatroModel();
  private readonly view:  BalatroView  = new BalatroView();

  /** @desc Creates the controller, wires all view callbacks and renders the initial state. */
  constructor() {
    this.view.setOnPlayHand(() => this.handlePlayHand());
    this.view.setOnDiscard(() => this.handleDiscard());
    this.view.setOnNewGame(() => this.handleNewGame());
    this.view.setOnSortHand(() => this.handleSortHand());
    this.view.setOnCardClick((index) => this.handleCardClick(index));
    this.render();
  }

  /** @desc Reads the current model state and passes it to the view for rendering. */
  private render(): void {
    this.view.update(this.model.getState());
  }

  /** @desc Handles the Play Hand button. */
  private handlePlayHand(): void {
    this.model.playHand();
    this.render();
  }

  /** @desc Handles the Discard button. */
  private handleDiscard(): void {
    this.model.discard();
    this.render();
  }

  /** @desc Handles the New Game button. */
  private handleNewGame(): void {
    this.model.newGame();
    this.render();
  }

  /** @desc Handles the Sort Hand button. */
  private handleSortHand(): void {
    this.model.sortHand();
    this.render();
  }

  /**
   * @desc Handles a card click.
   * @param index - 0-based index of the clicked card in the hand.
   */
  private handleCardClick(index: number): void {
    this.model.toggleCardSelection(index);
    this.render();
  }
}
