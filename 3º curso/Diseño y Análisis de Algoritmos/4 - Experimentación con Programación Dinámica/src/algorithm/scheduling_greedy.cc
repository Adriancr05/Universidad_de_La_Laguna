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

#include "../../include/algorithm/scheduling_greedy.h"
 
// Assigns each shift to the best available employee greedily for a single day.
Solution* SchedulingGreedy::solve(const Instance* instance) const {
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