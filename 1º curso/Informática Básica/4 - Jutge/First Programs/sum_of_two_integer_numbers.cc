/**
  * Universidad de La Laguna
  * Escuela Superior de Ingeniería y Tecnología
  * Grado en Ingeniería Informática
  * Informática Básica 2023-2024
  *
  * @file sum_of_two_integer_numbers.cc
  * @author Adrián Castro Rodríguez alu0101649931@ull.edu.es
  * @date Oct 7 2023
  * @brief The program reads two numbers and shows its sum.
  * @bug There are no known bugs
  * @see https://jutge.org/problems/P57548_en
  */

#include <iostream>

int main() {
  int primer_numero, segundo_numero;
  std::cin >> primer_numero >> segundo_numero;
  std::cout << primer_numero + segundo_numero << std::endl;
  return 0;
}
