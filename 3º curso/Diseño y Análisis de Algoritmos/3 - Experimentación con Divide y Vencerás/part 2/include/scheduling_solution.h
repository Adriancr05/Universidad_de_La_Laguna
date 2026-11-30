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

#ifndef SCHEDULING_SOLUTION_H
#define SCHEDULING_SOLUTION_H

#include <vector>
#include <iomanip>
#include <iostream>

#include "solution.h"
#include "scheduling_instance.h"

class SchedulingSolution : public Solution {
 public:
  SchedulingSolution(size_t num_employees, size_t num_days);

  inline int get(size_t e, size_t d) const { return X_[e][d]; }
  inline void set(size_t e, size_t d, int t) { X_[e][d] = t; }

  inline size_t num_employees() const { return X_.size(); }
  inline size_t num_days() const { return X_.empty() ? 0 : X_[0].size(); }

  int objective(const SchedulingInstance&) const;
  bool check_shifts(const SchedulingInstance&) const;
  bool check_free_days(const SchedulingInstance&) const;

  void print(const SchedulingInstance&, std::ostream& = std::cout) const;

 private:
  std::vector<std::vector<int>> X_;
};

#endif  // SCHEDULING_SOLUTION_H
