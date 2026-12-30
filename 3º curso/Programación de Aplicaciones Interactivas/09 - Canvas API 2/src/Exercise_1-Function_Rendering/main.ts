/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Apr 7 2026
 * @desc Main
 */

import { FunctionPlotter }   from './function_plotter.js';
import { HardcodedFunction } from './harcoded_function.js';
import { UserFunction }      from './user_function.js';
import { Function }          from './function.js';

function main(): void {
  const canvas = document.getElementById('plotCanvas')! as HTMLCanvasElement;
  const functionPlotter = new FunctionPlotter(canvas);
  const defaultFn: Function = new HardcodedFunction(
    'sin(x)',
    (x: number) => Math.sin(x)
  );

  functionPlotter.draw(defaultFn);
  wireInputPanel(functionPlotter);
  let currentFunction: Function = defaultFn;
  window.addEventListener('resize', () => {
    const dpr = window.devicePixelRatio ?? 1;
    const rect = canvas.getBoundingClientRect();
    canvas.width = Math.round(rect.width  * dpr);
    canvas.height = Math.round(rect.height * dpr);
    functionPlotter.redraw(currentFunction);
  });

  function wireInputPanel(plotter: FunctionPlotter): void {
    const input = document.getElementById('fnInput')! as HTMLInputElement;
    const button = document.getElementById('fnSubmit')! as HTMLButtonElement;
    const status = document.getElementById('fnStatus')! as HTMLElement;

    button.addEventListener('click', () => {
      const expression = input.value.trim();
      if (!expression) return;
      try {
        const userFunction = new UserFunction(expression);
        currentFunction = userFunction;
        plotter.draw(userFunction);
        status.textContent = '';
        status.classList.remove('error');
      } catch (error) {
        status.textContent = `Error: ${(error as Error).message}`;
        status.classList.add('error');
      }
    });

    input.addEventListener('keydown', (event: KeyboardEvent) => {
      if (event.key === 'Enter') button.click();
    });
  }
}

main();
