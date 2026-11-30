/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 * Práctica 5 - MS-CFLP-CI
 *
 * @author Adrián Castro Rodríguez
 * @since Apr 28 2026
 */

#ifndef GREEDY_CFLP_H
#define GREEDY_CFLP_H

#include "algorithm.h"
#include "../instance/cflp_instance.h"
#include "../solution/cflp_solution.h"

// Greedy algorithm that opens facilities by cost and assigns clients by cheapest supply cost.
class GreedyCFLP: public Algorithm {
 public:
  Solution* solve(const Instance*) const override;
};

#endif  // GREEDY_CFLP_H
