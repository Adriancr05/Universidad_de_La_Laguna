/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 *
 * @author Adrián Castro Rodríguez
 *         Román Gómez Delgado
 * @since Feb 24 2026
 * @desc Implementación de la Unidad de Control.
 *       Define la lógica aritmética de la máquina y las condiciones
 *       de salto necesarias para el control del flujo del programa.
 */

#include "../include/control_unit.h"

#include <stdexcept>

int ControlUnit::add(int a, int b) const {
  return a + b;
}

int ControlUnit::sub(int a, int b) const {
  return a - b;
}

int ControlUnit::mul(int a, int b) const {
  return a * b;
}

int ControlUnit::div(int a, int b) const {
  if (b == 0) {
    throw std::runtime_error("División por cero");
  }
  return a / b;
}

bool ControlUnit::jump() const {
  return true;
}

bool ControlUnit::jzero(int accumulator) const {
  return accumulator == 0;
}

bool ControlUnit::jgtz(int accumulator) const {
  return accumulator > 0;
}

