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

#ifndef ALGORITHM_H
#define ALGORITHM_H

#include "solution.h"
#include "instance.h"

class Algorithm {
 public:
  virtual Solution* solve(const Instance*) const = 0;
  virtual ~Algorithm() = default;
};

#endif  // ALGORITHM_H
