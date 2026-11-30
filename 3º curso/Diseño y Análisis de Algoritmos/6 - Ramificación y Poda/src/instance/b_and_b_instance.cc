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

#include "../../include/instance/b_and_b_instance.h"

// Reads points from file and precomputes all pairwise Euclidean distances.
BandBInstance::BandBInstance(std::string filename) {
  std::ifstream file(filename);
  if (!file.is_open()) throw std::runtime_error("Error opening " + filename);

  size_t size, dimensions;
  file >> size >> dimensions;
  points_.resize(size, std::vector<double>(dimensions));
  distances_.resize(size, std::vector<double>(size));

  for (size_t i = 0; i < size; i++) {
    for (size_t j = 0; j < dimensions; j++) {
      std::string token;
      file >> token;
      std::replace(token.begin(), token.end(), ',', '.');
      points_[i][j] = std::stod(token);
    }
  }

  for (size_t i = 0; i < size; i++) {
    distances_[i][i] = 0.0;
    for (size_t j = i + 1; j < size; j++) {
      double sum = 0.0;
      for (size_t k = 0; k < dimensions; k++) {
        double temp = points_[i][k] - points_[j][k];
        sum += temp * temp;
      }
      double dist = sqrt(sum);
      distances_[i][j] = dist;
      distances_[j][i] = dist;
    }
  }
}
