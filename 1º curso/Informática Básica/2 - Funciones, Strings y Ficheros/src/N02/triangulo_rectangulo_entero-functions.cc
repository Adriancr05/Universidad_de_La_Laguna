/**
  * Universidad de La Laguna
  * Escuela Superior de Ingeniería y Tecnología
  * Grado en Ingeniería Informática
  * Informática Básica 2023-2024
  *
  * @file triangulo_rectangulo_entero-functions.cc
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

void Usage(int argc, char* argv[]) {
  if (argc != 2) {
    std::cout << argv[0] << ": Falta un número natural como parámetro." << std::endl;
    std::cout << "Pruebe " << argv[0] << " --help para más información." << std::endl;
    exit(EXIT_SUCCESS);
  }
  std::string parameter = argv[1];
  if (parameter == "--help") {
    const std::string kHelpText = "Este programa calcula el los triángulos rectángulos e correspondientes a los primeros N números enteros, que el usuario tiene que introducir.";
    std::cout << kHelpText << std::endl;
    exit(EXIT_SUCCESS);
  }
}

std::vector<int> TRE(int number) {
  std::vector<int> tre;
  tre.push_back(number);
  if (number % 2 == 0) {
    tre.push_back(pow(number / 2, 2) - 1);
    tre.push_back(pow(number / 2, 2) + 1);
  }
  else {
    tre.push_back((number -1) * (((number - 1) / 2) + 1));
    tre.push_back((number -1) * (((number - 1) / 2) + 1) + 1);
  }
  return tre;
}
