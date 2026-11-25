/**
  * Universidad de La Laguna
  * Escuela Superior de Ingeniería y Tecnología
  * Grado en Ingeniería Informática
  * Informática Básica 2023-2024
  *
  * @file multiply.cc
  * @author Adrián Castro Rodríguez alu0101649931@ull.edu.es
  * @date Oct 7 2023
  * @brief The program reads two natural numbers and shows its product.
  * @bug There are no known bugs
  * @see https://jutge.org/problems/P31761_en
  */

#include <iostream>

int main() {
  unsigned long long int primer_numero, segundo_numero, producto;
  std::cin >> primer_numero >> segundo_numero;
  producto = primer_numero * segundo_numero;
  std::cout << producto << std::endl;
  return 0;
}
