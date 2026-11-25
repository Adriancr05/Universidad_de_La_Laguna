// AUTOR: Adrián Castro Rodríguez
// FECHA: 27 feb 2024
// EMAIL: alu0101649931@ull.edu.es
// VERSION: 1.0
// ASIGNATURA: Algoritmos y Estructuras de Datos
// PRÁCTICA Nº: 2

#pragma once

#include <iostream>
#include <cassert>

#include "vector_t.hpp"

using namespace std;

template<class T> class matrix_t {
 public:
   // constructor
  matrix_t(const int = 0, const int = 0);
  // destructor
  ~matrix_t();

  void resize(const int, const int);

  // getters
  int get_m(void) const;
  int get_n(void) const;

  // getters-setters
  T& at(const int, const int);
  T& operator()(const int, const int);

  // getters constantes
  const T& at(const int, const int) const;
  const T& operator()(const int, const int) const;

  // método escalera
  void escalera();

  // producto matricial
  void multiply(const matrix_t<T>&, const matrix_t<T>&);

  // método de escritura
  void write(ostream& = cout) const;
  // métodod de lectura
  void read(istream& = cin);

 private:
  int m_, n_; // m_ filas y n_ columnas
  vector_t<T> v_;

  int pos(const int, const int) const;
};

template<class T> matrix_t<T>::matrix_t(const int m, const int n) {
  m_ = m;
  n_ = n;
  v_.resize(m_ * n_);
}

template<class T> matrix_t<T>::~matrix_t() {}

template<class T> void matrix_t<T>::resize(const int m, const int n) {
  assert(m > 0 && n > 0);
  m_ = m;
  n_ = n;
  v_.resize(m_ * n_);
}

template<class T> inline int matrix_t<T>::get_m() const {
  return m_;
}

template<class T> inline int matrix_t<T>::get_n() const {
  return n_;
}

template<class T> T& matrix_t<T>::at(const int i, const int j) {
  assert(i > 0 && i <= get_m());
  assert(j > 0 && j <= get_n());
  return v_[pos(i, j)];
}

template<class T> T& matrix_t<T>::operator()(const int i, const int j) {
  return at(i, j);
}

template<class T> const T& matrix_t<T>::at(const int i, const int j) const {
  assert(i > 0 && i <= get_m());
  assert(j > 0 && j <= get_n());
  return v_[pos(i, j)];
}

template<class T> const T& matrix_t<T>::operator()(const int i, const int j) const {
  return at(i, j);
}

template<class T> void matrix_t<T>::write(ostream& os) const {
  os << get_m() << "x" << get_n() << endl;
  for (int i = 1; i <= get_m(); ++i) {
    for (int j = 1; j <= get_n(); ++j) {
      os << at(i, j) << "\t";
    }
    os << endl;
  }
  os << endl;
}

template<class T> void matrix_t<T>::read(istream& is) {
  is >> m_ >> n_;
  resize(m_, n_);
  for (int i = 1; i <= get_m(); ++i) {
    for (int j = 1; j <= get_n(); ++j) {
      is >> at(i, j);
    }
  }
}

template<class T> inline int matrix_t<T>::pos(const int i, const int j) const {
  assert(i > 0 && i <= get_m());
  assert(j > 0 && j <= get_n());
  return (i - 1) * get_n() + (j - 1);
}

template<class T> void matrix_t<T>::escalera() {
  vector_t<T> escalera {2 * m_};
  for (int i = 1, j = 1, k = 0; (i < m_) || (j < n_); i++, j++, k += 2) {
    escalera[k] = at(i, j);
    escalera[k + 1] = at(i, j + 1);
  }
  escalera.write();
}

template<class T> void matrix_t<T>::multiply(const matrix_t<T>& A, const matrix_t<T>& B) {
  assert(A.get_n() == B.get_m());
  resize(A.get_m(), B.get_n());
  for (int i = 1; i <= m_; i++) {
    for (int j = 1; j <= n_; j++) {
      at(i, j) = 0;
      for (int k = 1; k <= A.get_n(); k++) {
        at(i, j) += A(i, k) * B(k, j);
      }
    }
  }
}
