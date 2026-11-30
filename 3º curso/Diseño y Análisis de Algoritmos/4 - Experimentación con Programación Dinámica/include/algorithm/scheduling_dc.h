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
 
#ifndef SCHEDULING_DC_H
#define SCHEDULING_DC_H

#include <numeric>
#include <climits>
#include <algorithm>

#include "divide_and_conquer.h"
#include "../instance/scheduling_instance.h"
#include "../solution/scheduling_solution.h"

// Concrete divide-and-conquer implementation that splits problems by days and merges solutions.
class SchedulingDC : public DivideAndConquer {
 public:
  SchedulingDC(const Instance* instance, Algorithm* small_solver);
  bool small(const Instance*) const override;
  Solution* solve_small(const Instance*) const override;
  std::pair<const Instance*, const Instance*> divide(const Instance*) const override;
  Solution* combine(const Solution*, const Solution*) const override;
 private:
  const SchedulingInstance* inst_ = nullptr;
  Algorithm* small_solver_ = nullptr;
};
 
#endif  // SCHEDULING_DC_H
 