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

#ifndef SCHEDULING_SOLUTION_H
#define SCHEDULING_SOLUTION_H

#include <vector>
#include <iomanip>
#include <iostream>

#include "solution.h"
#include "../instance/scheduling_instance.h"

// Represents a complete schedule as an employee-day matrix with shift assignments.
class SchedulingSolution : public Solution {
 public:
  SchedulingSolution(size_t, size_t);

  inline int get(size_t e, size_t d) const { return schedule_[e][d]; }
  inline void set(size_t e, size_t d, int t) { schedule_[e][d] = t; }

  inline size_t num_employees() const { return schedule_.size(); }
  inline size_t num_days() const { return schedule_.empty() ? 0 : schedule_[0].size(); }

  int objective(const SchedulingInstance&) const;
  bool check_shifts(const SchedulingInstance&) const;
  bool check_free_days(const SchedulingInstance&) const;

  void print(const SchedulingInstance&, long long, std::ostream& = std::cout) const;

 private:
  std::vector<std::vector<int>> schedule_;
};

#endif  // SCHEDULING_SOLUTION_H
