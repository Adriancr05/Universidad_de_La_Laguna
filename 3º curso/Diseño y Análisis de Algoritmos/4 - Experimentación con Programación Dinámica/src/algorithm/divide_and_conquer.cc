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

#include "../../include/algorithm/divide_and_conquer.h"

// Implements the recursive divide-and-conquer strategy to solve scheduling problems.
Solution* DivideAndConquer::solve(const Instance* instance) const {
  if (small(instance)) {
    return solve_small(instance);
  } else {
    auto [left, right] = divide(instance);
    Solution* S1 = solve(left);
    Solution* S2 = solve(right);
    Solution* S  = combine(S1, S2);
    delete left;
    delete right;
    delete S1;
    delete S2;
    return S;
  }
}