/**
  * Universidad de La Laguna
  * Escuela Superior de Ingeniería y Tecnología
  * Grado en Ingeniería Informática
  * Informática Básica 2023-2024
  *
  * @file count_vowels-main.cc
  * @author Adrián Castro Rodríguez alu0101649931@ull.edu.es
  * @date Oct 29 2023
  * @brief The program reads a string and shows the number of vowels it has.
  * @bug There are no known bugs
  * @see https://docs.google.com/presentation/d/1iSWdZlfWgzYYn3oltNdKtGJynhskDQAK8UxbsHDs9K0/edit#slide=id.g8aa71130c2_0_143
  */

#include <iostream>
#include <cstdlib>
#include <string>

#include "count_vowels-functions.h"

int main(int argc, char* argv[]) {
  Usage(argc, argv);
  std::string text = argv[1];
  std::cout << CountVowels(text) << std::endl;
  return 0;
}
