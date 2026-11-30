/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since May 12 2026
 * @desc Entry point for the Trapezoidal Rule Calculator SPA.
 */

import { IntegralController } from './controller/IntegralController.js';

/** @desc Bootstraps the Integral application. */
function main(): void {
  new IntegralController();
}

main();
