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

#include "../include/matrix.h"

Matrix::Matrix() {
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<int> size_dist(1, 50);
  std::uniform_int_distribution<int> val_dist(0, 10000);
  n_ = size_dist(gen);
  m_ = size_dist(gen);
  v_.resize(n_ * m_);
  for (int& value : v_) {
    value = val_dist(gen);
  }
}

Matrix::Matrix(const int n, const int m) : n_(n), m_(m) {
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<int> val_dist(0, 10000);
  v_.resize(n_ * m_);
  for (int& value : v_) {
    value = val_dist(gen);
  }
}

Matrix::~Matrix() {}

void Matrix::resize(const int n, const int m) {
  assert(n > 0 && m > 0);
  n_ = n;
  m_ = m;
  v_.resize(n_ * m_);
}

int& Matrix::operator() (const int i, const int j) {
  assert(i > 0 && i <= get_n());
  assert(j > 0 && j <= get_m());
  return v_[(i - 1) * get_m() + (j - 1)];
}

const int Matrix::operator() (const int i, const int j) const {
  assert(i > 0 && i <= get_n());
  assert(j > 0 && j <= get_m());
  return v_[(i - 1) * get_m() + (j - 1)];
}

std::ostream& operator<<(std::ostream& os, const Matrix& M) {
  for (int i = 1; i <= M.get_n(); ++i) {
    for (int j = 1; j <= M.get_m(); ++j) {
      os << M(i, j) << "\t";
    }
    os << std::endl;
  }
  os << std::endl;
  return os;
}

std::istream& operator>>(std::istream& is, Matrix& M) {
  int n, m;
  is >> n >> m;
  M.resize(n, m);
  for (int i = 1; i <= M.get_n(); ++i) {
    for (int j = 1; j <= M.get_m(); ++j) {
      is >> M(i, j);
    }
  }
  return is;
}
