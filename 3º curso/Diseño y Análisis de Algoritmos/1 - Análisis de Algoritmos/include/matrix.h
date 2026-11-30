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

#ifndef MATRIX_H
#define MATRIX_H

#include <vector>
#include <random>
#include <cassert>
#include <iostream>

class Matrix {
 public:
  Matrix();
  Matrix(const int, const int);
  ~Matrix();
  void resize(const int, const int);
  inline int get_n(void) const { return n_; }
  inline int get_m(void) const { return m_; }
  int& operator() (const int, const int);
  const int operator() (const int, const int) const;
  void write(std::ostream& = std::cout) const;
  void read(std::istream& = std::cin);
 private:
  int n_, m_;
  std::vector<int> v_;
};

std::ostream& operator<<(std::ostream&, const Matrix&);
std::istream& operator>>(std::istream&, Matrix&);

#endif  // MATRIX_H
