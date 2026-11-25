/**
  * Universidad de La Laguna
  * Escuela Superior de Ingeniería y Tecnología
  * Grado en Ingeniería Informática
  * Informática Básica 2023-2024
  *
  * @file integer_division_and_remainder_of_two_natural_numbers.cc
  * @author Adrián Castro Rodríguez alu0101649931@ull.edu.es
  * @date Oct 7 2023
  * @brief The program reads two numbers and shows the quotient and the remainder of its division.
  * @bug There are no known bugs
  * @see https://jutge.org/problems/P48107_en
  */

#include <iostream>

int main() {
  unsigned int dividendo, divisor;
  std::cin >> dividendo >> divisor;
  std::cout << dividendo / divisor << " " << dividendo % divisor << std::endl;
  return 0;
}
