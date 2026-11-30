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

#ifndef INSTANCE_H
#define INSTANCE_H

#include "matrix.h"

class Instance {
 public:
  virtual ~Instance() = default;
};

class MatrixInstance : public Instance {
 public:
  MatrixInstance() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> size_dist(1, 50);
    int a = size_dist(gen);
    int b = size_dist(gen);
    int c = size_dist(gen);
    A_ = Matrix(a, b);
    B_ = Matrix(b, c);
  }
  MatrixInstance(const Matrix& A, const Matrix& B) : A_(A), B_(B) {}
  inline const Matrix& get_A() const { return A_; }
  inline const Matrix& get_B() const { return B_; }
 private:
  Matrix A_, B_;
};

#endif  // INSTANCE_H
