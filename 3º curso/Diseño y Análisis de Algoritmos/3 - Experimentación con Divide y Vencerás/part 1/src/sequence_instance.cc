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

#include "../include/sequence_instance.h"

SequenceInstance::SequenceInstance(size_t size) {
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<int> val_dist(0, 10000);
  seq_.resize(size);
  for (int& value : seq_) {
    value = val_dist(gen);
  }
}

std::ostream& operator<<(std::ostream& os, const SequenceInstance& seq) {
  os << '[';
  for (size_t i = 0; i < seq.get_seq().size(); i++) {
    os << seq.get_seq()[i] << (i != seq.get_seq().size() - 1 ? ", " : "");
  }
  os << ']';
  return os;
}