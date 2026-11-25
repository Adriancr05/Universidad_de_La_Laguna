/**
  * Universidad de La Laguna
  * Escuela Superior de Ingeniería y Tecnología
  * Grado en Ingeniería Informática
  * Informática Básica 2023-2024
  *
  * @file find_letter-functions.cc
  * @author Adrián Castro Rodríguez alu0101649931@ull.edu.es
  * @date Oct 29 2023
  * @brief The program reads a string and a letter and shows the position of the letter in the string.
  * @bug There are no known bugs
  * @see https://docs.google.com/presentation/d/1iSWdZlfWgzYYn3oltNdKtGJynhskDQAK8UxbsHDs9K0/edit#slide=id.g8aa71130c2_0_143
  */

#include <iostream>
#include <cstdlib>
#include <string>

#include "find_letter-functions.h"

void Usage(int argc, char *argv[]) {
  if (argc != 3) {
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

int FindLetter(std::string text, char letter) {
  int position = -1;
  for (int i = 0; i < text.size(); i++) {
    if (text[i] == letter) {
      position = i;
      break;
    }
  }
  return position;
}
