/**
  * Universidad de La Laguna
  * Escuela Superior de Ingeniería y Tecnología
  * Grado en Ingeniería Informática
  * Informática Básica 2023-2024
  *
  * @file min_max-main.cc
  * @author Adrián Castro Rodríguez alu0101649931@ull.edu.es
  * @date Oct 29 2023
  * @brief The program reads a number and shows the digits of the number with maximum and minimum value.
  * @bug There are no known bugs
  * @see https://docs.google.com/presentation/d/1iSWdZlfWgzYYn3oltNdKtGJynhskDQAK8UxbsHDs9K0/edit#slide=id.g8aa71130c2_0_143
  */

#include <iostream>
#include <cstdlib>
#include <vector>
#include <string>

#include "min_max-functions.h"

int main(int argc, char* argv[]) {
  Usage(argc, argv);
  int number = std::stoi(argv[1]);
  std::cout << "El dígito menor de " << number << " es " << Min(Decomposition(number)) << std::endl;
  std::cout << "El dígito mayor de " << number << " es " << Max(Decomposition(number)) << std::endl;
  return 0;
}
