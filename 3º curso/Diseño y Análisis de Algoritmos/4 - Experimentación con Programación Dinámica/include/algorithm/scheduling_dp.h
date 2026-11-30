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

#ifndef SCHEDULING_DP_H
#define SCHEDULING_DP_H

#include "../algorithm/algorithm.h"
#include "../instance/scheduling_instance.h"
#include "../solution/scheduling_solution.h"

// Implements dynamic programming to optimally solve single-day scheduling problems.
class SchedulingDP : public Algorithm {
 public:
  Solution* solve(const Instance*) const override;
};

#endif  // SCHEDULING_DP_H