/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Apr 7 2026
 * @desc Main - Entry point for the ellipse rendering application
 */

import { EllipseController } from './ellipse-controller.js';

function main(): void {
  try {
    new EllipseController('plotCanvas');
    console.log('Ellipse renderer initialized successfully');
  } catch (error) {
    console.error('Failed to initialize ellipse renderer:', error);
    const statusSpan = document.getElementById('fnStatus');
    if (statusSpan) {
      statusSpan.textContent = `Initialization error: ${(error as Error).message}`;
      statusSpan.classList.add('error');
    }
  }
}

main();