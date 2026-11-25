/**
  * Universidad de La Laguna
  * Escuela Superior de Ingeniería y Tecnología
  * Grado en Ingeniería Informática
  * Informática Básica 2023-2024
  *
  * @author Adrián Castro Rodríguez au0101649931@ull.edu.es
  * @date Nov 3 2023
  * @brief The program reads a string and returns a substring depending on two given parametrs.
  * @bug There are no known bugs
  */

#include <iostream>
#include <cstdlib>
#include <string>

#include "substring-functions.h"

void Usage(int argc, char* argv[]) {
  if (argc != 4) {
    std::cout << argv[0] << ": Falta una cadena de texto o un número natural como parámetro." << std::endl;
    std::cout << "Pruebe " << argv[0] << " --help para más información." << std::endl;
    exit(EXIT_SUCCESS);
  }
  std::string parameter = argv[1];
  if (parameter == "--help") {
    const std::string kHelpText = "Este programa lee una cadena str y dos números pos y len, que el usuario tiene que introducir, y devuelve la subcadena que comienza en la posición pos y contiene len caracteres.";
    std::cout << kHelpText << std::endl;
    exit(EXIT_SUCCESS);
  }
}

std::string substr(std::string& str, size_t pos, size_t len) {
  std::string result;
  for (size_t i {pos}; i < pos + len; i++) {
    if (i >= str.size()) {
      break;
    }
    result.push_back(str[i]);
  }
  return result;
}
