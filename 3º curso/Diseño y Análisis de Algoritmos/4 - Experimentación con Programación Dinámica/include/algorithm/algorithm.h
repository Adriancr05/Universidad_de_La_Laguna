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

#ifndef ALGORITHM_H
#define ALGORITHM_H

#include "../instance/instance.h"
#include "../solution/solution.h"

// Abstract interface that defines the contract for all scheduling algorithms.
class Algorithm {
 public:
  virtual Solution* solve(const Instance*) const = 0;
  virtual ~Algorithm() = default;
};

#endif  // ALGORITHM_H