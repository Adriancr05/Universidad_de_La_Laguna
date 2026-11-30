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

#ifndef GVNS_CFLP_H
#define GVNS_CFLP_H

#include <array>
#include <vector>
#include <random>
#include <algorithm>

#include "algorithm.h"
#include "grasp_clfp.h"
#include "local_search.h"
#include "../instance/cflp_instance.h"
#include "../solution/cflp_solution.h"

// Number of neighborhood operators used in the VND-RL improvement phase.
constexpr int num_operators = 4;

// GVNS metaheuristic for MS-CFLP-CI.
class GVNS_CFLP : public Algorithm {
 public:
  GVNS_CFLP(int = 3, int = 1000);
  Solution* solve(const Instance*) const override;
 private:
  int k_max_;
  int iterations_;
  CFLPSolution* shaking(const CFLPSolution*, const CFLPInstance*, int) const;
  CFLPSolution* vnd_rl(CFLPSolution*, const CFLPInstance*) const;
};

bool shift(CFLPSolution*&, const CFLPInstance*);

#endif  // GVNS_CFLP_H