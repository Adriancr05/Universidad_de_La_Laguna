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

#ifndef B_AND_B_SOLUTION_H
#define B_AND_B_SOLUTION_H

#include <set>
#include <vector>

#include "solution.h"
#include "../instance/b_and_b_instance.h"

// Represents a solution for the branch and bound problem (set of selected points).
class BandBSolution: public Solution {
 public:
  BandBSolution(
    double total_dist = 0.0,
    const std::set<int>& points_idx = {},
    const std::vector<std::vector<double>>& points_pos = {})
    : total_dist_(total_dist),
      points_idx_(points_idx),
      points_pos_(points_pos),
      node_count_(0) {}

  inline const double get_total_dist() const { return total_dist_; }
  inline void set_total_dist(const double dist) { total_dist_ = dist; }
  inline const size_t get_size() const { return points_idx_.size(); }
  inline const std::set<int>& get_points_idx() const { return points_idx_; }
  inline const std::vector<std::vector<double>>& get_points_pos() const { return points_pos_; }

  inline size_t get_node_count() const { return node_count_; }
  inline void set_node_count(size_t count) { node_count_ = count; }

  void add_point(int, const std::vector<double>&, double);
  bool is_better(const Solution*) const override;
  void print(const Instance*, long long, const std::string&, std::ostream& = std::cout) const override;

 private:
  double total_dist_;
  std::set<int> points_idx_;
  std::vector<std::vector<double>> points_pos_;
  size_t node_count_;
};

#endif  // B_AND_B_SOLUTION_H
