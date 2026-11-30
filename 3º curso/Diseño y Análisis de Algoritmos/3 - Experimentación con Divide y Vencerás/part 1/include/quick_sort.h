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

#ifndef QUICK_SORT
#define QUICK_SORT

#include "sequence_instance.h"
#include "sequence_solution.h"
#include "divide_and_conquer.h"

class QuickSort : public DivideAndConquer {
 public:
  bool small(const Instance*) const override;
  Solution* solve_small(const Instance*) const override;
  std::pair<const Instance*, const Instance*> divide(const Instance*) const override;
  Solution* combine(const Solution*, const Solution*) const override;
};

#endif  // QUICK_SORT