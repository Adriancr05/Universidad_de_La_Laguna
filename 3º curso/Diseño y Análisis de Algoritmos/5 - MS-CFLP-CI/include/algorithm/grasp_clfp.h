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

#ifndef GRASP_CFLP_H
#define GRASP_CFLP_H

#include <random>
#include <algorithm>

#include "algorithm.h"
#include "local_search.h"
#include "../instance/cflp_instance.h"
#include "../solution/cflp_solution.h"

// GRASP metaheuristic for MS-CFLP-CI combining a randomized constructive phase with local search improvement.
class GRASP_CFLP: public Algorithm {
 public:
  GRASP_CFLP(int = 10, int = 1000);
  Solution* solve(const Instance*) const override;
  CFLPSolution* constructive_fase(const CFLPInstance*) const;
 private:
  int rcl_size_;
  int iterations_;
};

#endif  // GRASP_CFLP_H
