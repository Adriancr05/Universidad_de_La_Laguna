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

#include "../include/quick_sort.h"

bool QuickSort::small(const Instance* instance) const {
  const auto* seq_instance = dynamic_cast<const SequenceInstance*>(instance);
  return seq_instance->get_size() <= 1;
}

Solution* QuickSort::solve_small(const Instance* instance) const {
  const auto* seq_instance = dynamic_cast<const SequenceInstance*>(instance);
  return new SequenceSolution(seq_instance->get_seq());
}

std::pair<const Instance*, const Instance*> QuickSort::divide(const Instance* instance) const {
  const auto* seq_instance = dynamic_cast<const SequenceInstance*>(instance);
  if (!seq_instance) {
    throw std::runtime_error("Invalid instance");
  }
  const std::vector<int>& seq = seq_instance->get_seq();
  if (seq.size() <= 1) return { new SequenceInstance(seq), new SequenceInstance({}) };
  int pivot = seq.back();
  std::vector<int> left;
  std::vector<int> right;
  for (size_t i = 0; i < seq.size() - 1; ++i) {
    if (seq[i] < pivot)
      left.push_back(seq[i]);
    else
      right.push_back(seq[i]);
  }
  if (left.empty()) {
    // El pivote es el mínimo: si fuera a la derecha, la subinstancia tendría el mismo
    // tamaño que la original y la recursión no terminaría (por ejemplo, con [5, 5]).
    // Como es menor o igual que todos los demás, va solo a la izquierda.
    left.push_back(pivot);
  } else {
    right.insert(right.begin(), pivot);
  }
  // Ambas subinstancias son estrictamente menores que la original
  return { new SequenceInstance(left), new SequenceInstance(right) };
}

Solution* QuickSort::combine(const Solution* solution1, const Solution* solution2) const {
  const auto* left  = dynamic_cast<const SequenceSolution*>(solution1);
  const auto* right = dynamic_cast<const SequenceSolution*>(solution2);
  if (!left || !right) {
    throw std::runtime_error("Tipo de solución inválido");
  }
  std::vector<int> merged;
  std::vector<int> l = left->get_seq();
  std::vector<int> r = right->get_seq();
  merged.reserve(l.size() + r.size());
  merged.insert(merged.end(), l.begin(), l.end());
  merged.insert(merged.end(), r.begin(), r.end());
  return new SequenceSolution(merged);
}