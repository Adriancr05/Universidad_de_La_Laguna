/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since May 5 2026
 * @desc Entry point for the Balatro SPA.
 */

import { BalatroController } from './controller/BalatroController.js';

/** @desc Bootstraps the Balatro application. */
function main(): void {
  new BalatroController();
}

main();
