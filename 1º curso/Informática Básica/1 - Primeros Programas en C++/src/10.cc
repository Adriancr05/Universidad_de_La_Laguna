/**
  * Universidad de La Laguna
  * Escuela Superior de Ingeniería y Tecnología
  * Grado en Ingeniería Informática
  * Informática Básica 2023-2024
  *
  * @file 10.cc
  * @author Adrián Castro Rodríguez alu0101649931@ull.edu.es
  * @date Oct 23 2023
  * @brief The program shows the divisors of a given number.
  * @bug There are no known bugs
  * @see https://docs.google.com/document/d/1IVXL8p2OQH20hNdabSTur1dDnDyKI8XYvHtJt19KTjg/edit#heading=h.gjdgxs
  */

#include <iostream>

int main() {
  int numero;
  std::cout << "Introduzca número: ";
  std::cin >> numero;
  for (int i = 1; i <= numero; i++) {
    if (numero % i == 0) {
      std::cout << i << " ";
    }
  }
  std::cout << std::endl;
  return 0;
}
