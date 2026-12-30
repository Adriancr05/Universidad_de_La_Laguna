/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Feb 02 2026
 * @desc Add one second
 *       The program that adds one second to a clock time, given its hours,
 *       minutes and seconds.
 * @see {@link https://jutge.org/problems/P70955}
 */

'use strict';

function adjustTime(hours, minutes, seconds) {
  if (seconds === 60) {
    seconds = 0;
    minutes++;
  }
  if (minutes === 60) {
    minutes = 0;
    hours++;
  }
  hours = hours === 24 ? 0 : hours;
  hours = hours < 10 ? '0' + hours : hours;
  minutes = minutes < 10 ? '0' + minutes : minutes;
  seconds = seconds < 10 ? '0' + seconds : seconds;
  return hours + ':' + minutes + ':' + seconds;
}

function processInput() {
  const readline = require('readline');

  const lineReader = readline.createInterface({
    input: process.stdin,
    output: process.stdout,
    terminal: false,
  });

  lineReader.on('line', (line) => {
    const time = line.trim().split(' ', 3);
    console.log(adjustTime(+time[0], +time[1], +time[2] + 1));
  });

  lineReader.on('close', () => {
    process.exit(0);
  });
}

processInput();
