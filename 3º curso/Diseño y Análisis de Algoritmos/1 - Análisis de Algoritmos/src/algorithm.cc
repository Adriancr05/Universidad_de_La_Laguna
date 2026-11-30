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

#include "../include/algorithm.h"

Solution* MatrixProductRows::solve(const Instance* instance) const {
  const MatrixInstance* mi = dynamic_cast<const MatrixInstance*>(instance);
  if (!mi) throw std::invalid_argument("Instancia incompatible");
  const Matrix& A = mi->get_A();
  const Matrix& B = mi->get_B();
  if (A.get_m() != B.get_n()) throw std::invalid_argument("Dimensiones incompatibles");
  int n = A.get_n();
  int m = B.get_m();
  Matrix C {n, m};
  for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= m; j++) {
      C(i, j) = 0;
      for (int k = 1; k <= A.get_m(); k++) {
        C(i, j) += A(i, k) * B(k, j);
      }
    }
  }
  return new MatrixSolution(C);
}

Solution* MatrixProductColumns::solve(const Instance* instance) const {
  const MatrixInstance* mi = dynamic_cast<const MatrixInstance*>(instance);
  if (!mi) throw std::invalid_argument("Instancia incompatible");
  const Matrix& A = mi->get_A();
  const Matrix& B = mi->get_B();
  if (A.get_m() != B.get_n()) throw std::invalid_argument("Dimensiones incompatibles");
  int n = A.get_n();
  int m = B.get_m();
  Matrix C {n, m};
  for (int j = 1; j <= m; j++) {
    for (int i = 1; i <= n; i++) {
      C(i, j) = 0;
      for (int k = 1; k <= A.get_m(); k++) {
        C(i, j) += A(i, k) * B(k, j);
      }
    }
  }
  return new MatrixSolution(C);
}
