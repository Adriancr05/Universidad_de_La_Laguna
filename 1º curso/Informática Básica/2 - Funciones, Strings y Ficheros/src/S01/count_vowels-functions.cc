/**
  * Universidad de La Laguna
  * Escuela Superior de Ingeniería y Tecnología
  * Grado en Ingeniería Informática
  * Informática Básica 2023-2024
  *
  * @file count_vowels-functions.cc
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

void Usage(int argc, char* argv[]) {
  if (argc != 2) {
    std::cout << argv[0] << ": Falta una cadena de texto como parámetro." << std::endl;
    std::cout << "Pruebe " << argv[0] << " --help para más información." << std::endl;
    exit(EXIT_SUCCESS);
  }
  std::string parameter = argv[1];
  if (parameter == "--help") {
    const std::string kHelpText = "Este programa calcula el número de vocales de una cadena de texto, que el usuario tiene que introducir.";
    std::cout << kHelpText << std::endl;
    exit(EXIT_SUCCESS);
  }
}

int CountVowels(const std::string& text) {
  int vowels = 0;
  for (int i = 0; i < text.size(); i++) {
    if (tolower(text[i]) == 'a' || tolower(text[i]) == 'e' || tolower(text[i]) == 'i' || tolower(text[i]) == 'o' || tolower(text[i]) == 'u') {
      vowels++;
    }
  }
  return vowels;
}
