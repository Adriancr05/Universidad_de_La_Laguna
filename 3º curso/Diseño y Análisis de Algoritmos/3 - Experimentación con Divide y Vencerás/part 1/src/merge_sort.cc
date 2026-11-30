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

#include "../include/merge_sort.h"

bool MergeSort::small(const Instance* instance) const {
  const auto* seq_instance = dynamic_cast<const SequenceInstance*>(instance);
  return seq_instance->get_size() <= 1;
}

Solution* MergeSort::solve_small(const Instance* instance) const {
  const auto* seq_instance = dynamic_cast<const SequenceInstance*>(instance);
  return new SequenceSolution(seq_instance->get_seq());
}

std::pair<const Instance*, const Instance*> MergeSort::divide(const Instance* instance) const {
  const auto* seq_instance = dynamic_cast<const SequenceInstance*>(instance);
  const std::vector<int>& seq = seq_instance->get_seq();
  size_t mid = seq.size() / 2;
  std::vector<int> left(seq.begin(), seq.begin() + mid);
  std::vector<int> right(seq.begin() + mid, seq.end());
  return {new SequenceInstance(left), new SequenceInstance(right)};
}

Solution* MergeSort::combine(const Solution* solution1, const Solution* solution2) const {
  const auto* left  = dynamic_cast<const SequenceSolution*>(solution1);
  const auto* right = dynamic_cast<const SequenceSolution*>(solution2);
  const std::vector<int>& l = left->get_seq();
  const std::vector<int>& r = right->get_seq();
  std::vector<int> merged;
  merged.reserve(l.size() + r.size());
  size_t i = 0, j = 0;
  while (i < l.size() && j < r.size()) {
    if (l[i] <= r[j]) {
      merged.push_back(l[i++]);
    } else {
      merged.push_back(r[j++]);
    }
  }
  while (i < l.size()) merged.push_back(l[i++]);
  while (j < r.size()) merged.push_back(r[j++]);
  return new SequenceSolution(merged);
}
