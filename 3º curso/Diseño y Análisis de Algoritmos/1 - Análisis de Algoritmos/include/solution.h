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

#ifndef SOLUTION_H
#define SOLUTION_H

#include "matrix.h"

class Solution {
 public:
  virtual ~Solution() = default;
};

class MatrixSolution : public Solution {
 public:
  explicit MatrixSolution(const Matrix& C) : C_(C) {}
  inline const Matrix& get_C() const { return C_; }
 private:
  Matrix C_;
};

#endif  // SOLUTION_H
