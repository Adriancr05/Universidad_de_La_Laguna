/**
  * Universidad de La Laguna
  * Escuela Superior de Ingeniería y Tecnología
  * Grado en Ingeniería Informática
  * Informática Básica 2023-2024
  *
  * @file 17.cc
  * @author Adrián Castro Rodríguez alu0101649931@ull.edu.es
  * @date Oct 23 2023
  * @brief The program shows the sum of all even numbers in the Fibonacci series that are less than 1000.
  * @bug There are no known bugs
  * @see https://docs.google.com/document/d/1IVXL8p2OQH20hNdabSTur1dDnDyKI8XYvHtJt19KTjg/edit#heading=h.gjdgxs
  */

#include <iostream>
#include <vector>

std::vector<int> Fibonacci() {
  int a = 0, b = 1, c;
  std::vector<int> fibonacci_series;
  while (a < 1000) {
    fibonacci_series.emplace_back(a);
    c = a + b;
    a = b;
    b = c;
  }
  return fibonacci_series;
}

int main() {
  int sum = 0;
  for (int i = 0; i < Fibonacci().size(); i++) {
    if (Fibonacci()[i] % 2 == 0) {
      sum += Fibonacci()[i];
    }
  }
  std::cout << sum << std::endl;
  return 0;
}
