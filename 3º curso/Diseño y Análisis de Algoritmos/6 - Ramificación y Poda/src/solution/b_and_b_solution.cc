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

#include "../../include/solution/b_and_b_solution.h"

// Adds a new point to the solution and updates total distance.
void BandBSolution::add_point(int idx, const std::vector<double>& pos, double dist) {
  points_idx_.insert(idx);
  points_pos_.push_back(pos);
  total_dist_ += dist;
}

// Outputs the solution including points, distances, execution time and number of nodes generated.
void BandBSolution::print(const Instance* instance, long long time, const std::string& filename, std::ostream& os) const {
  std::string solution_set = "{";
  for (const int idx : points_idx_) solution_set += std::to_string(idx) + ", ";
  solution_set.resize(solution_set.length() - 2);
  solution_set += '}';
  const auto* inst = dynamic_cast<const BandBInstance*>(instance);
  os << "Filename         : " << filename << std::endl;
  os << "Number of points : " << inst->get_num_points() << std::endl;
  os << "Dimensions       : " << (*inst)[0].size() << std::endl;
  os << "Solution size    : " << points_idx_.size() << std::endl;
  os << "Total distance   : " << total_dist_ << std::endl;
  os << "Solution set     : " << solution_set << std::endl;
  if (node_count_ > 0) os << "Nodes generated  : " << node_count_ << std::endl;
  os << "Time (ms)        : " << time / 1000.0 << std::endl;
}

// Compares total distance; larger distance is considered better.
bool BandBSolution::is_better(const Solution* solution) const {
  const auto* other = dynamic_cast<const BandBSolution*>(solution);
  return total_dist_ > other->total_dist_;
}
