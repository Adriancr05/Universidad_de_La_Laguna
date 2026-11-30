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

#include "../../include/algorithm/greedy_b_and_b.h"

// Greedy selection: repeatedly picks farthest point from current centroid.
Solution* GreedyBandB::solve(const Instance* instance) const {
  const auto* inst = dynamic_cast<const BandBInstance*>(instance);
  BandBSolution* solution = new BandBSolution();
  size_t num_points = inst->get_num_points();
  std::vector<double> center = center_of_gravity(inst->get_points());
  std::vector<bool> pending(num_points, true);

  while (solution->get_size() < size_) {
    size_t max_idx = 0;
    while (!pending[max_idx]) max_idx++;
    double max_dist = euclidian_distance(center, (*inst)[max_idx]);
    for (size_t i = max_idx + 1; i < num_points; i++) {
      if (pending[i]) {
        double new_dist = euclidian_distance(center, (*inst)[i]);
        if (new_dist > max_dist) {
          max_idx = i;
          max_dist = new_dist;
        }
      }
    }

    double dist = 0.0;
    for (const int idx : solution->get_points_idx()) {
      dist += (*inst)(max_idx, idx);
    }
    solution->add_point(max_idx, (*inst)[max_idx], dist);
    pending[max_idx] = false;
    center = center_of_gravity(solution->get_points_pos());
  }

  return solution;
}

// Calculates Euclidean distance between two points.
double euclidian_distance(const std::vector<double>& a, const std::vector<double>& b) {
  double sum = 0.0;
  for (size_t i = 0, dimensions = a.size(); i < dimensions; i++) {
    sum += (a[i] - b[i]) * (a[i] - b[i]);
  }
  return sqrt(sum);
}

// Computes the centroid (average coordinate) of a set of points.
std::vector<double> center_of_gravity(const std::vector<std::vector<double>>& points) {
  size_t num_points = points.size();
  size_t dimensions = points[0].size();
  std::vector<double> solution(dimensions);
  for (size_t i = 0; i < dimensions; i++) {
    double sum = 0.0;
    for (size_t j = 0; j < num_points; j++) {
      sum += points[j][i];
    }
    solution[i] = sum / num_points;
  }
  return solution;
}
