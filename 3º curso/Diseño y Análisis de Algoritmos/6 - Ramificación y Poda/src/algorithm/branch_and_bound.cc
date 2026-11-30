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

#include "../../include/algorithm/branch_and_bound.h"

// Solves the maximum diversity problem with a branch & bound algorithm.
Solution* BranchAndBound::solve(const Instance* instance) const {
  const auto* inst = dynamic_cast<const BandBInstance*>(instance);
  BandBSolution* best = dynamic_cast<BandBSolution*>(GreedyBandB(size_).solve(instance));
  double lower_bound = best->get_total_dist();
  const size_t num_points = inst->get_num_points();
  std::priority_queue<Node> open_nodes;
  size_t node_count = 0;

  // Global maximum pairwise distance
  double global_max_dist = 0.0;
  for (size_t i = 0; i < num_points; ++i) {
    double row_max = get_max(inst->get_distances_()[i]);
    if (row_max > global_max_dist) {
      global_max_dist = row_max;
    }
  }

  // Root nodes
  for (size_t i = 0; i < num_points; ++i) {
    // Maximum theoretical diversity for a solution of size z
    double upper_bound = (static_cast<double>(size_) * (size_ - 1) / 2.0) * global_max_dist;
    if (upper_bound > lower_bound) {
      Node node;
      node.points_idx = { static_cast<int>(i) };
      node.actual_dist = 0.0;
      node.upper_bound = upper_bound;
      open_nodes.push(node);
      node_count++;
    }
  }

  // Main B&B loop
  while (!open_nodes.empty()) {
    Node current = open_nodes.top();
    open_nodes.pop();

    // Prune non-promising node
    if (current.upper_bound <= lower_bound) continue;

    // Complete solution
    if (current.points_idx.size() == size_) {
      if (current.actual_dist > lower_bound) {
        lower_bound = current.actual_dist;
        delete best;
        best = new BandBSolution();
        for (const int idx : current.points_idx) {
          double dist = 0.0;
          for (const int other : best->get_points_idx()) {
            dist += (*inst)(idx, other);
          }
          best->add_point(idx, (*inst)[idx], dist);
        }
      }
      continue;
    }

    // Branch
    for (size_t j = 0; j < num_points; ++j) {
      if (current.points_idx.count(static_cast<int>(j))) continue;

      // Distance contributed by adding j
      double dist_to_current = 0.0;
      for (const int p : current.points_idx) {
        dist_to_current += (*inst)(j, p);
      }
      double child_actual = current.actual_dist + dist_to_current;

      // Optimistic bound
      double child_upper_bound = compute_upper_bound(
        inst,
        current.points_idx,
        static_cast<int>(j),
        current.actual_dist,
        global_max_dist,
        size_
      );

      // Prune
      if (child_upper_bound <= lower_bound) continue;

      Node child;
      child.points_idx = current.points_idx;
      child.points_idx.insert(static_cast<int>(j));
      child.actual_dist = child_actual;
      child.upper_bound = child_upper_bound;
      open_nodes.push(child);
      node_count++;
    }
  }

  best->set_node_count(node_count);
  return best;
}

// Returns the maximum value in a vector.
double get_max(const std::vector<double>& numbers) {
  double max = numbers[0];
  for (size_t i = 1; i < numbers.size(); i++) {
    if (numbers[i] > max) max = numbers[i];
  }
  return max;
}

// Returns the index of the maximum value in a vector.
size_t get_max_idx(const std::vector<double>& numbers) {
  size_t max_idx = 0;
  for (size_t i = 1; i < numbers.size(); i++) {
    if (numbers[i] > numbers[max_idx]) max_idx = i;
  }
  return max_idx;
}

// Returns a boolean mask of available points.
std::vector<bool> get_available_points(const std::set<int>& points, size_t total_points) {
  std::vector<bool> available(total_points, true);
  for (const int idx : points) available[idx] = false;
  return available;
}

// Optimistic upper bound
double compute_upper_bound(const BandBInstance* inst, const std::set<int>& current_points,
  int candidate, double actual_dist, double global_max_dist, size_t solution_size) {
  double dist_to_current = 0.0;
  for (const int p : current_points) {
    dist_to_current += (*inst)(candidate, p);
  }

  size_t current_size = current_points.size();
  size_t new_size = current_size + 1;
  size_t remaining = solution_size - new_size;

  double child_actual = actual_dist + dist_to_current;
  double future_to_selected = remaining * new_size * global_max_dist;
  double future_between_future = (remaining * (remaining - 1) / 2.0) * global_max_dist;

  return child_actual + future_to_selected + future_between_future;
}
