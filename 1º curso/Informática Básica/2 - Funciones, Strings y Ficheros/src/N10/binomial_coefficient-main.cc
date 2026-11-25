/**
  * Universidad de La Laguna
  * Escuela Superior de Ingeniería y Tecnología
  * Grado en Ingeniería Informática
  * Informática Básica 2023-2024
  *
  * @file binomial_coefficient-main.cc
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

int main(int argc, char* argv[]) {
  Usage(argc, argv);
  int n = std::stoi(argv[1]);
  int k = std::stoi(argv[2]);
  std::cout << BinomialCoefficient(n, k) << std::endl;
  return 0;
}
