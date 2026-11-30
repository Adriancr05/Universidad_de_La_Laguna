/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 * Práctica 6 - Branch & Bound
 *
 * @author Adrián Castro Rodríguez
 * @since May 12 2026
 */

#ifndef GREEDY_B_AND_B
#define GREEDY_B_AND_B

#include <cmath>

#include "algorithm.h"
#include "../instance/b_and_b_instance.h"
#include "../solution/b_and_b_solution.h"

// Implements a greedy heuristic for maximum dispersion (farthest point from center).
class GreedyBandB: public Algorithm {
 public:
  explicit GreedyBandB(size_t size) : size_(size) {}
  Solution* solve(const Instance*) const override;
 private:
  size_t size_;
};

// Helper functions used by the greedy algorithm.
double euclidian_distance(const std::vector<double>&, const std::vector<double>&);
std::vector<double> center_of_gravity(const std::vector<std::vector<double>>&);

#endif  // GREEDY_B_AND_B
