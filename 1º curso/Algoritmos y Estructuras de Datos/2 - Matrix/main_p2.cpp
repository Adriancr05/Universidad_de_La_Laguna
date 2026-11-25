// AUTOR: Adrián Castro Rodríguez
// FECHA: 27 feb 2024
// EMAIL: alu0101649931@ull.edu.es
// VERSION: 1.0
// ASIGNATURA: Algoritmos y Estructuras de Datos
// PRÁCTICA Nº: 2

#include <iostream>
#include <cmath>

#include "rational_t.hpp"
#include "vector_t.hpp"
#include "matrix_t.hpp"

using namespace std;

int main() {
  rational_t a(1, 2), b(3);

  cout << "a + b: ";
  (a+b).write();

  cout << "b - a: ";
  (b-a).write();

  cout << "a * b: ";
  (a*b).write();

  cout << "a / b: ";
  (a/b).write();

  cout << endl;

  vector_t<double> v, w;
  v.read(), v.write();
  w.read(), w.write();

  cout << "Producto escalar de vector_t<double>: " << scal_prod(v, w) << endl << endl;

  vector_t<rational_t> x, y;
  x.read(), x.write();
  y.read(), y.write();

  cout << "Producto escalar de vector_t<rational_t>: " << scal_prod(x, y) << endl << endl;

  matrix_t<double> A, B, C;
  A.read(), A.write();
  B.read(), B.write();

  C.multiply(A, B);
  cout << "Multiplicación de matrices A y B: " << endl;
  C.write();

  // método escalera
  A.escalera();

  return 0;
}
