/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 * Práctica 3 - Experimentación con Divide y Vencerás
 *
 * @author Adrián Castro Rodríguez
 * @author Román Gómez Delgado
 * @since Feb 24 2026
 */

#include "../include/chronometer.h"

void Chronometer::start()  {
  start_ = std::chrono::high_resolution_clock::now();
  running_ = true;
}

void Chronometer::stop() {
  if (running_) {
    end_ = std::chrono::high_resolution_clock::now();
    running_ = false;
  }
}

void Chronometer::restart() {
  running_ = false;
}

long long Chronometer::get_time() const {
  if (running_) {
    auto now = std::chrono::high_resolution_clock::now();
    return std::chrono::duration_cast<std::chrono::microseconds>(now - start_).count();
  } else {
    return std::chrono::duration_cast<std::chrono::microseconds>(end_ - start_).count();
  }
}
