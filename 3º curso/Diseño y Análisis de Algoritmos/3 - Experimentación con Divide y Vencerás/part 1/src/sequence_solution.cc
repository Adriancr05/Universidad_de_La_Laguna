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

#include "../include/sequence_solution.h"

std::ostream& operator<<(std::ostream& os, const SequenceSolution& seq) {
  os << '[';
  for (size_t i = 0; i < seq.get_seq().size(); i++) {
    os << seq.get_seq()[i] << (i != seq.get_seq().size() - 1 ? ", " : "");
  }
  os << ']';
  return os;
}