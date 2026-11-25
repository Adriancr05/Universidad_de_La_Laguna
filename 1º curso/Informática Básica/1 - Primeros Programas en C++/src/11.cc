/**
  * Universidad de La Laguna
  * Escuela Superior de Ingeniería y Tecnología
  * Grado en Ingeniería Informática
  * Informática Básica 2023-2024
  *
  * @file 11.cc
  * @author Adrián Castro Rodríguez alu0101649931@ull.edu.es
  * @date Oct 23 2023
  * @brief The program reads a number n and shows the first n numbers of the Fibonacci series.
  * @bug There are no known bugs
  * @see https://docs.google.com/document/d/1IVXL8p2OQH20hNdabSTur1dDnDyKI8XYvHtJt19KTjg/edit#heading=h.gjdgxs
  */

#include <iostream>

int main() {
  int n, a = 0, b = 1, c;
  std::cout << "Introduzca número: ";
  std::cin >> n;
  for (int i = 0; i <= n; i++) {
    std::cout << a << " ";
    c = a + b;
    a = b;
    b = c;
  }
  std::cout << std::endl;
  return 0;
}
