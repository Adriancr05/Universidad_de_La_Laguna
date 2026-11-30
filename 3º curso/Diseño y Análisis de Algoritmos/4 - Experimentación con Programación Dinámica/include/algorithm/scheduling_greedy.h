/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 * Práctica 4 - Experimentación con Programación Dinámica
 *
 * @author Adrián Castro Rodríguez
 * @author Román Gómez Delgado
 * @since Mar 17 2026
 */

#ifndef SCHEDULING_GREEDY_H
#define SCHEDULING_GREEDY_H

#include "divide_and_conquer.h"
#include "../instance/scheduling_instance.h"
#include "../solution/scheduling_solution.h"

// Assigns shifts greedily by selecting the best available employee for each position.
class SchedulingGreedy : public Algorithm {
 public:
  Solution* solve(const Instance*) const override;
};
 
#endif  // SCHEDULING_GREEDY_H
 