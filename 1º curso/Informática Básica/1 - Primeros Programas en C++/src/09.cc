/**
  * Universidad de La Laguna
  * Escuela Superior de Ingeniería y Tecnología
  * Grado en Ingeniería Informática
  * Informática Básica 2023-2024
  *
  * @file 09.cc
  * @author Adrián Castro Rodríguez alu0101649931@ull.edu.es
  * @date Oct 23 2023
  * @brief The program reads a number and shows the powers of two from the 0th to the given.
  * @bug There are no known bugs
  * @see https://docs.google.com/document/d/1IVXL8p2OQH20hNdabSTur1dDnDyKI8XYvHtJt19KTjg/edit#heading=h.gjdgxs
  */

#include <iostream>
#include <cmath>

int main() {
  int exponente;
  std::cout << "Introduzca número: ";
  std::cin >> exponente;
  for (int i = 0; i <= exponente; i++) {
    std::cout << pow(2, i) << " ";
  }
  std::cout << std::endl;
  return 0;
}
