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

int main(int argc, char* argv[]) {
  Usage(argc, argv);
  std::string str {argv[1]};
  size_t pos {static_cast<size_t>(std::stoi(argv[2]))};
  size_t len {static_cast<size_t>(std::stoi(argv[3]))};
  std::cout << substr(str, pos, len) << std::endl;
  return 0;
}
