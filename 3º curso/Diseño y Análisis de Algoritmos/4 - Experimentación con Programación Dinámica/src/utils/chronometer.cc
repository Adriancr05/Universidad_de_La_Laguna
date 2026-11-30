/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 * Práctica 4 - Experimentación con Programación Dinámica
 *
 * @author Adrián Castro Rodríguez
 * @author Román Gómez Delgado
 * @since Mar 17 2026
 */

#include "../../include/utils/chronometer.h"

// Starts the timer and marks the beginning of execution.
void Chronometer::start()  {
  start_ = std::chrono::high_resolution_clock::now();
  running_ = true;
}

// Stops the timer and records the end time.
void Chronometer::stop() {
  if (running_) {
    end_ = std::chrono::high_resolution_clock::now();
    running_ = false;
  }
}

// Resets the timer by setting it to a non-running state.
void Chronometer::restart() {
  running_ = false;
}

// Returns the elapsed time in microseconds between start and stop.
long long Chronometer::get_time() const {
  if (running_) {
    auto now = std::chrono::high_resolution_clock::now();
    return std::chrono::duration_cast<std::chrono::microseconds>(now - start_).count();
  } else {
    return std::chrono::duration_cast<std::chrono::microseconds>(end_ - start_).count();
  }
}
