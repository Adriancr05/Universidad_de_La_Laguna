/**
  * Universidad de La Laguna
  * Escuela Superior de Ingeniería y Tecnología
  * Grado en Ingeniería Informática
  * Informática Básica 2023-2024
  *
  * @file integer_division_and_remainder_of_an_integer_number_by_a_natural_number.cc
  * @author Adrián Castro Rodríguez alu0101649931@ull.edu.es
  * @date Oct 7 2023
  * @brief The program reads integer number and a natural one and shows the quotient and the remainder of its division in that order.
  * @bug There are no known bugs
  * @see https://jutge.org/problems/P92351_en
  */

#include <iostream>

int main() {
  int dividendo, divisor;
  std::cin >> dividendo >> divisor;
  if (dividendo > 0 || dividendo % divisor == 0) {
    std::cout << dividendo / divisor << " " << dividendo % divisor << std::endl;
  }
  else {
    std::cout << dividendo / divisor - 1 << " " << dividendo % divisor + divisor << std::endl;
  }
  return 0;
}
