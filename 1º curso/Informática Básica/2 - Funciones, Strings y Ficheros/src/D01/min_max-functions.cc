/**
  * Universidad de La Laguna
  * Escuela Superior de Ingeniería y Tecnología
  * Grado en Ingeniería Informática
  * Informática Básica 2023-2024
  *
  * @file min_max-functions.cc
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

void Usage(int argc, char* argv[]) {
  if (argc != 2) {
    std::cout << argv[0] << ": Falta un número natural como parámetro." << std::endl;
    std::cout << "Pruebe " << argv[0] << " --help para más información." << std::endl;
    exit(EXIT_SUCCESS);
  }
  std::string parameter = argv[1];
  if (parameter == "--help") {
    const std::string kHelpText = "Este programa calcula el valor máximo y mínimo de número, que el usuario tiene que introducir.";
    std::cout << kHelpText << std::endl;
    exit(EXIT_SUCCESS);
  }
}

std::vector<int> Decomposition(int number) {
  std::vector<int> digits;
  while (number > 0) {
    digits.push_back(number % 10);
    number /= 10;
  }
  return digits;
}

int Max(std::vector<int> digits) {
  int max = digits[0];
  for (int i = 1; i < digits.size(); i++) {
    if (digits[i] > max) {
      max = digits[i];
    }
  }
  return max;
}

int Min(std::vector<int> digits) {
  int min = digits[0];
  for (int i = 1; i < digits.size(); i++) {
    if (digits[i] < min) {
      min = digits[i];
    }
  }
  return min;
}
