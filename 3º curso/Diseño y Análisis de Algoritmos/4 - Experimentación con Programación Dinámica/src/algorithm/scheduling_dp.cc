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

#include "../../include/algorithm/scheduling_dp.h"

// Solves a single-day scheduling problem using dynamic programming to maximize satisfaction.
Solution* SchedulingDP::solve(const Instance* instance) const {
  const auto* inst = dynamic_cast<const SchedulingInstance*>(instance);
  size_t E = inst->num_employees();
  size_t T = inst->num_shifts();

  auto* sol = new SchedulingSolution(E, 1);

  std::vector<size_t> slots;
  slots.push_back(0); 
  for (size_t t = 0; t < T; ++t) {
    int required = inst->required(0, t);
    for (int i = 0; i < required; ++i) {
      slots.push_back(t);
    }
  }
  size_t K = slots.size() - 1; 

  std::vector<std::vector<int>> s(E + 1, std::vector<int>(K + 1, 0));
  for (size_t e = 1; e <= E; ++e) {
    for (size_t k = 1; k <= K; ++k) {
      size_t t = slots[k];
      int sat = inst->satisfaction(e - 1, 0, t);
      int option_skip   = s[e - 1][k];
      int option_assign = s[e - 1][k - 1] + sat;
      s[e][k] = std::max(option_skip, option_assign);
    }
  }

  size_t k = K;
  for (size_t e = E; e >= 1 && k >= 1; --e) {
    if (s[e][k] != s[e - 1][k]) {
      sol->set(e - 1, 0, static_cast<int>(slots[k]));
      --k;
    }
  }

  return sol;
}