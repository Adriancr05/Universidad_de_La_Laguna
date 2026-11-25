/**
  * Universidad de La Laguna
  * Escuela Superior de Ingeniería y Tecnología
  * Grado en Ingeniería Informática
  * Informática Básica 2023-2024
  *
  * @file binomial_coefficient-functions.cc
  * @author Adrián Castro Rodríguez alu0101649931@ull.edu.es
  * @date Oct 30 2023
  * @brief The program reads two numbers, n and k, and calculate its binomial coefficient according to the formula C(n, k)=n!/(k!·(n - k)!).
  * @bug There are no known bugs
  * @see https://docs.google.com/presentation/d/1iSWdZlfWgzYYn3oltNdKtGJynhskDQAK8UxbsHDs9K0/edit#slide=id.g8aa71130c2_0_143
  */

#include <iostream>
#include <cstdlib>
#include <string>

#include "binomial_coefficient-functions.h"

void Usage(int argc, char *argv[]) {
  if (argc != 2) {
    std::cout << argv[0] << ": Falta una cadena de texto como parámetro." << std::endl;
    std::cout << "Pruebe " << argv[0] << " --help para más información." << std::endl;
    exit(EXIT_SUCCESS);
  }
  std::string parameter = argv[1];
  if (parameter == "--help") {
    const std::string kHelpText = "Este programa calcula el coeficiente binomial de dos números n y k, que el usuario tiene que introducir, según la fórmula C(n, k)=n!/(k!·(n - k)!).";
    std::cout << kHelpText << std::endl;
    exit(EXIT_SUCCESS);
  }
}

int Factorial(int number) {
  for (int i = number - 1; i > 0; i--) {
    number *= i;
  }
  return number;
}

double BinomialCoefficient(int n, int k) {
  return static_cast<double>(Factorial(n)) / static_cast<double>((Factorial(k) * Factorial(n - k)));
}
