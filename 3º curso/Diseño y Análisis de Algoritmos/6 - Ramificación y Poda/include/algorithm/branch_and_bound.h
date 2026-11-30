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

#ifndef BRANCH_AND_BOUND
#define BRANCH_AND_BOUND

#include <set>
#include <queue>
#include <vector>

#include "algorithm.h"
#include "greedy_b_and_b.h"
#include "../instance/b_and_b_instance.h"
#include "../solution/b_and_b_solution.h"

// Represents a partial solution being explored in the search tree.
struct Node {
  double actual_dist;
  double upper_bound;
  std::set<int> points_idx;
  bool operator<(const Node& other) const { return upper_bound < other.upper_bound; }
};

// Implements the Branch and Bound algorithm for maximum dispersion problem.
class BranchAndBound: public Algorithm {
 public:
  explicit BranchAndBound(size_t size) : size_(size) {}
  Solution* solve(const Instance*) const override;
 private:
  size_t size_;
};

// Helper functions used by the B&B algorithm.
double get_max(const std::vector<double>&);
size_t get_max_idx(const std::vector<double>&);
std::vector<bool> get_available_points(const std::set<int>&, size_t);
double compute_upper_bound( const BandBInstance*, const std::set<int>&, int, double, double, size_t);

#endif  // BRANCH_AND_BOUND