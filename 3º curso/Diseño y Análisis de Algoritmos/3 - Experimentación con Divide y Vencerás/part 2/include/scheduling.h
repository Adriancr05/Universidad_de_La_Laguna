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

#ifndef SCHEDULING_H
#define SCHEDULING_H

#include <numeric>
#include <climits>
#include <algorithm>

#include "divide_and_conquer.h"
#include "scheduling_instance.h"
#include "scheduling_solution.h"

class Scheduling : public DivideAndConquer {
 public:
  explicit Scheduling(const Instance*);
  bool small(const Instance*) const override;
  Solution* solve_small(const Instance*) const override;
  std::pair<const Instance*, const Instance*> divide(const Instance*) const override;
  Solution* combine(const Solution*, const Solution*) const override;
 private:
  const SchedulingInstance* inst_ = nullptr;
};

#endif  // SCHEDULING_H