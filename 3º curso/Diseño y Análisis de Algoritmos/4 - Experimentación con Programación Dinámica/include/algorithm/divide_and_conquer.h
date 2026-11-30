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

#ifndef DIVIDE_AND_CONQUER
#define DIVIDE_AND_CONQUER

#include <utility>

#include "../algorithm/algorithm.h"

// Abstract base class implementing the recursive divide-and-conquer strategy pattern.
class DivideAndConquer : public Algorithm {
 public:
  Solution* solve(const Instance*) const override;
  virtual bool small(const Instance*) const = 0;
  virtual Solution* solve_small(const Instance*) const = 0;
  virtual std::pair<const Instance*, const Instance*> divide(const Instance*) const = 0;
  virtual Solution* combine(const Solution*, const Solution*) const = 0;
};

#endif  // DIVIDE_AND_CONQUER