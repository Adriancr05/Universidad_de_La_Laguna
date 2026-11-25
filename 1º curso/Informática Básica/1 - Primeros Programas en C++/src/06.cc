/**
  * Universidad de La Laguna
  * Escuela Superior de Ingeniería y Tecnología
  * Grado en Ingeniería Informática
  * Informática Básica 2023-2024
  *
  * @file 06.cc
  * @author Adrián Castro Rodríguez alu0101649931@ull.edu.es
  * @date Oct 23 2023
  * @brief The program reads a number and shows with the digits in reverse order.
  * @see https://docs.google.com/document/d/1IVXL8p2OQH20hNdabSTur1dDnDyKI8XYvHtJt19KTjg/edit#heading=h.gjdgxs
  */

#include <iostream>
#include <string>

int main() {
  std::string numero;
  std::cout << "Introduzca número: ";
  std::cin >> numero;
  for (int i = numero.size(); i >= 0; i--) {
    std::cout << numero[i];
  }
  std::cout << std::endl;
  return 0;
}
