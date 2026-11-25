/**
  * Universidad de La Laguna
  * Escuela Superior de Ingeniería y Tecnología
  * Grado en Ingeniería Informática
  * Informática Básica 2023-2024
  *
  * @file 06.cc
  * @author Adrián Castro Rodríguez alu0101649931@ull.edu.es
  * @date Oct 23 2023
  * @brief The program reads a sequence of numbers in which the first number indicates the number of remaining numbers to be read and displays the numbers in the reverse order of how they appear.
  * @see https://docs.google.com/document/d/1IVXL8p2OQH20hNdabSTur1dDnDyKI8XYvHtJt19KTjg/edit#heading=h.gjdgxs
  */

#include <iostream>
#include <vector>

int main() {
  int n, x;
  std::vector<int> numeros;
  std::cin >> n;
  for (int i = 0; i < n; i++) {
    std::cin >> x;
    numeros.emplace_back(x);
  }
  for (int i = n - 1; i >= 0; i--) {
    std::cout << numeros[i] << " ";
  }
  std::cout << std::endl;
  return 0;
}
