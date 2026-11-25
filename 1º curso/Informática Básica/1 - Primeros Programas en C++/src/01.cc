/**
  * Universidad de La Laguna
  * Escuela Superior de Ingeniería y Tecnología
  * Grado en Ingeniería Informática
  * Informática Básica 2023-2024
  *
  * @file 01.cc
  * @author Adrián Castro Rodríguez alu0101649931@ull.edu.es
  * @date Oct 23 2023
  * @brief The program reads a number and shows if it's even or odd.
  * @bug There are no known bugs
  * @see https://docs.google.com/document/d/1IVXL8p2OQH20hNdabSTur1dDnDyKI8XYvHtJt19KTjg/edit#heading=h.gjdgxs
  */

#include <iostream>

int main() {
  int numero;
  std::cout << "Introduzca un número: ";
  std::cin >> numero;
  if (numero % 2 == 0) {
    std::cout << "Su número es par" << std::endl;
  }
  else {
    std::cout << "Su número es impar" << std::endl;
  }
  return 0;
}
