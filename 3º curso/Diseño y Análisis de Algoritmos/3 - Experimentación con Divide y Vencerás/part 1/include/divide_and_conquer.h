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

#ifndef DIVIDE_AND_CONQUER
#define DIVIDE_AND_CONQUER

#include "algorithm.h"
#include "stack_overflow.h"

class DivideAndConquer : public Algorithm {
 public:
  Solution* solve(const Instance*) const override;
  virtual bool small(const Instance*) const = 0;
  virtual Solution* solve_small(const Instance*) const = 0;
  virtual std::pair<const Instance*, const Instance*> divide(const Instance*) const = 0;
  virtual Solution* combine(const Solution*, const Solution*) const = 0;
 private:
  Solution* solve(const Instance*, int depth) const;
};

#endif  // DIVIDE_AND_CONQUER