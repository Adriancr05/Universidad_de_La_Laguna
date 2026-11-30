/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 * Práctica 3 - Experimentación con Divide y Vencerás
 *
 * @author Adrián Castro Rodríguez
 * @author Román Gómez Delgado
 * @since Feb 24 2026
 */

#ifndef SEQUENCE_SOLUTION_H
#define SEQUENCE_SOLUTION_H

#include <vector>
#include <iostream>

#include "solution.h"

class SequenceSolution : public Solution {
 public:
  explicit SequenceSolution(const std::vector<int>& seq = {}) : seq_(seq) {}
  inline const std::vector<int>& get_seq() const { return seq_; }
 private:
  std::vector<int> seq_;
};

std::ostream& operator<<(std::ostream&, const SequenceSolution&);

#endif  // SEQUENCE_SOLUTION_H