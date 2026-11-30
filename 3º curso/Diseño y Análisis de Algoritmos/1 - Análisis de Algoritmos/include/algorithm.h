/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Asignatura: Diseño y Análisis de Algoritmos
 * Curso: 3º
 * Práctica 1: Análisis de Algoritmos
 * Autor: Adrián Castro Rodríguez
 * Correo: alu0101649931@ull.edu.es
 * Fecha: 11/02/2026
 */

#ifndef ALGORITHM_H
#define ALGORITHM_H

#include "solution.h"
#include "instance.h"

class Algorithm {
 public:
  virtual Solution* solve(const Instance* instance) const = 0;
  virtual ~Algorithm() = default;
};

class MatrixProductRows : public Algorithm {
 public:
  Solution* solve(const Instance* instance) const override;
};

class MatrixProductColumns : public Algorithm {
 public:
  Solution* solve(const Instance* instance) const override;
};

#endif  // ALGORITHM_H
