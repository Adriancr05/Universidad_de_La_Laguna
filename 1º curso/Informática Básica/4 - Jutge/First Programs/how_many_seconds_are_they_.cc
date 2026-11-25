/**
  * Universidad de La Laguna
  * Escuela Superior de Ingeniería y Tecnología
  * Grado en Ingeniería Informática
  * Informática Básica 2023-2024
  *
  * @file how_many_seconds_are_they?.cc
  * @author Adrián Castro Rodríguez alu0101649931@ull.edu.es
  * @date Oct 7 2023
  * @brief The program reads a number of years, days, hours, minutes and seconds and shows its equivalent in seconds.
  * @bug There are no known bugs
  * @see https://jutge.org/problems/P70955_en
  */

#include <iostream>

int main() {
  int years, days, hours, minutes, seconds;
  std::cin >> years >> days >> hours >> minutes >> seconds;
  std::cout << years * 365 * 24 * 60 * 60 + days * 24 * 60 * 60 + hours * 60 * 60 + minutes * 60 + seconds << std::endl;
  return 0;
}
