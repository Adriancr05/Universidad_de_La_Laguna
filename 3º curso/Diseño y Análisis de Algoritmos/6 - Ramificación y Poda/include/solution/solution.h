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

#ifndef SOLUTION_H
#define SOLUTION_H

#include <string>
#include <iostream>

#include "../instance/instance.h"

// Abstract base class that all specific solution types must inherit from.
class Solution {
 public:
  virtual ~Solution() = default;
  virtual bool is_better(const Solution*) const = 0;
  virtual void print(const Instance*, long long, const std::string&, std::ostream& = std::cout) const = 0;
};

#endif  // SOLUTION_H
