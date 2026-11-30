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

#ifndef B_AND_B_INSTANCE_H
#define B_AND_B_INSTANCE_H

#include <cmath>
#include <string>
#include <vector>
#include <fstream>
#include <algorithm>

#include "instance.h"

// Represents a problem instance with points and precomputed Euclidean distances.
class BandBInstance: public Instance {
 public:
  explicit BandBInstance(std::string);
  inline const std::vector<std::vector<double>>& get_points() const { return points_; }
  inline const std::vector<std::vector<double>>& get_distances_() const { return distances_; }
  inline const double& operator()(size_t i, size_t j) const { return distances_[i][j]; }
  inline const std::vector<double> operator[](size_t i) const { return points_[i]; }
  inline const size_t get_num_points() const { return points_.size(); }
 private:
  std::vector<std::vector<double>> points_;
  std::vector<std::vector<double>> distances_;
};

#endif  // B_AND_B_INSTANCE_H
