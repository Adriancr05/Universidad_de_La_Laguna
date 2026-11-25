/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Algoritmos y Estructuras de Datos
 *
 * @author Adrián Castro Rodríguez alu0101649931@ull.edu.es
 * @date Oct 21 2023
 * @brief Programa de prueba de la clase "rational_t"
 */

#include <iostream>
#include <cmath>

#include "rational_t.hpp"

int main() {
  rational_t a(1, 2), b(3), c;

  std::cout << "a.value()= " << a.value() << std::endl;
  std::cout << "b.value()= " << b.value() << std::endl;
  std::cout << "c.value()= " << c.value() << std::endl;

  std::cout << "a: ";
  a.write();
  std::cout << "b: ";
  b.write();

  c.read();
  std::cout << "c: ";
  c.write();

  rational_t x(1, 3), y(2, 3);
  x.write();
  y.write();
  std::cout << "x == y? " << (x.is_equal(y) ? "true" : "false") << std::endl;
  std::cout << "x < y? " << (x.is_greater(y) ? "true" : "false") << std::endl;
  std::cout << "x > y? " << (x.is_less(y) ? "true" : "false") << std::endl;

  std::cout << "a + b: ";
  a.add(b).write();

  std::cout << "b - a: ";
  b.substract(a).write();

  std::cout << "a * b: ";
  a.multiply(b).write();

  std::cout << "a / b: ";
  a.divide(b).write();

  return 0;
}
