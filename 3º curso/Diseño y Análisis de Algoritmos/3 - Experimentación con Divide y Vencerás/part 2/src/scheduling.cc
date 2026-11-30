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

#include "../include/scheduling.h"

Scheduling::Scheduling(const Instance* instance)
  : inst_(dynamic_cast<const SchedulingInstance*>(instance)) {}

bool Scheduling::small(const Instance* instance) const {
  const auto* inst = dynamic_cast<const SchedulingInstance*>(instance);
  return inst->num_days() <= 1;
}

Solution* Scheduling::solve_small(const Instance* instance) const {
  const auto* inst = dynamic_cast<const SchedulingInstance*>(instance);
  size_t E = inst->num_employees();
  size_t T = inst->num_shifts();
  auto* sol = new SchedulingSolution(E, 1);
  std::vector<bool> assigned(E, false);
  for (size_t t = 0; t < T; ++t) {
    int best_val = -1;
    int best_emp = -1;
    for (size_t e = 0; e < E; ++e) {
      if (!assigned[e] && inst->satisfaction(e, 0, t) > best_val) {
        best_val = inst->satisfaction(e, 0, t);
        best_emp = static_cast<int>(e);
      }
    }
    if (best_emp != -1) {
      sol->set(best_emp, 0, static_cast<int>(t));
      assigned[best_emp] = true;
    }
  }
  return sol;
}

std::pair<const Instance*, const Instance*> Scheduling::divide(const Instance* instance) const {
  const auto* inst = dynamic_cast<const SchedulingInstance*>(instance);
  size_t mid = inst->num_days() / 2;
  const auto* left  = new SchedulingInstance(*inst, 0,   mid);
  const auto* right = new SchedulingInstance(*inst, mid, inst->num_days());
  return {left, right};
}

Solution* Scheduling::combine(const Solution* solution1, const Solution* solution2) const {
  const auto* left  = dynamic_cast<const SchedulingSolution*>(solution1);
  const auto* right = dynamic_cast<const SchedulingSolution*>(solution2);
  size_t E  = left->num_employees();
  size_t D1 = left->num_days();
  size_t D2 = right->num_days();
  size_t D  = D1 + D2;
  auto* sol = new SchedulingSolution(E, D);

  for (size_t e = 0; e < E; ++e) {
    for (size_t d = 0; d < D1; ++d) sol->set(e, d,      left->get(e, d));
    for (size_t d = 0; d < D2; ++d) sol->set(e, d + D1, right->get(e, d));
  }

  if (!inst_) return sol;

  for (size_t e = 0; e < E; ++e) {
    int required_rest = inst_->free_days(e);
    int current_rest = 0;
    for (size_t d = 0; d < D; ++d) if (sol->get(e, d) == -1) current_rest++;

    while (current_rest > required_rest) {
      int best_day   = -1;
      int best_shift = -1;
      int best_val   = -1;
      for (size_t d = 0; d < D; ++d) {
        if (sol->get(e, d) == -1) {
          for (size_t t = 0; t < inst_->num_shifts(); ++t) {
            if (inst_->satisfaction(e, d, t) > best_val) {
              best_val   = inst_->satisfaction(e, d, t);
              best_day   = static_cast<int>(d);
              best_shift = static_cast<int>(t);
            }
          }
        }
      }
      if (best_day == -1) break;
      sol->set(e, best_day, best_shift);
      current_rest--;
    }

    while (current_rest < required_rest) {
      int worst_day = -1;
      int worst_val = INT_MAX;
      for (size_t d = 0; d < D; ++d) {
        if (sol->get(e, d) != -1) {
          int t = sol->get(e, d);
          int covering = 0;
          for (size_t e2 = 0; e2 < E; ++e2) if (sol->get(e2, d) == t) covering++;
          if (covering > inst_->required(d, t) && inst_->satisfaction(e, d, t) < worst_val) {
            worst_val = inst_->satisfaction(e, d, t);
            worst_day = static_cast<int>(d);
          }
        }
      }
      if (worst_day == -1) break;
      sol->set(e, worst_day, -1);
      current_rest++;
    }
  }
  return sol;
}