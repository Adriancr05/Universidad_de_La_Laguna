/**
  * Universidad de La Laguna
  * Escuela Superior de Ingeniería y Tecnología
  * Grado en Ingeniería Informática
  * Informática Básica 2023-2024
  *
  * @file triangulo_rectangulo_entero-main.cc
  * @author Adrián Castro Rodríguez alu0101649931@ull.edu.es
  * @date Oct 30 2023
  * @brief The program reads a number n and shows the integer right angled triangles corresponding to the first n integers.
  * @bug There are no known bugs
  * @see https://docs.google.com/presentation/d/1iSWdZlfWgzYYn3oltNdKtGJynhskDQAK8UxbsHDs9K0/edit#slide=id.g8aa71130c2_0_143
  */

#include <iostream>
#include <cstdlib>
#include <string>
#include <vector>
#include <cmath>

#include "triangulo_rectangulo_entero-functions.h"

int main(int argc, char* argv[]) {
  Usage(argc, argv);
  int number = std::stoi(argv[1]);
  for (int i = 3; i <= number + 3; i++) {
    std::cout << TRE(i)[0] << " " << TRE(i)[1] << " " << TRE(i)[2] << std::endl;
  }
  return 0;
}
