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

#ifndef SEQUENCE_INSTANCE_H
#define SEQUENCE_INSTANCE_H

#include <vector>
#include <random>
#include <iostream>

#include "instance.h"

class SequenceInstance : public Instance {
 public:
  explicit SequenceInstance(size_t = 100);
  explicit SequenceInstance(const std::vector<int>& seq) : seq_(seq) {}
  inline const std::vector<int>& get_seq() const { return seq_; }
  inline size_t get_size() const { return seq_.size(); }
 private:
  std::vector<int> seq_;
};

std::ostream& operator<<(std::ostream&, const SequenceInstance&);

#endif  // SEQUENCE_INSTANCE_H