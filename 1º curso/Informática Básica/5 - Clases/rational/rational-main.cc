#include <iostream>
#include <cstdlib>
#include <fstream>

#include "rational.h"

void Usage(int argc, char* argv[]) {
  if (argc != 3) {
    std::cout << "./racionales -- Números Racionales" << std::endl
              << "Modo de uso: ./racionales fichero_entrada fichero_salida"
              << std::endl << "Pruebe ./racionales --help para más información"
              << std::endl;
    exit(0);
  }
  std::string parameter = argv[1];
  if (parameter == "--help") {
    std::cout << "./racionales -- Números Racionales" << std::endl
              << "Modo de uso: ./racionales fichero_entrada fichero_salida"
              << std::endl << "fichero_entrada: Fichero de texto conteniendo"
              << " líneas con un par de números racionales: a/b c/d separados"
              << " por un espacio" << std::endl << "fichero_salida: Fichero de"
              << "texto que contendrá líneas con las operaciones realizadas:"
              << " a/b + c/d = n/m" << std::endl;
    exit(0);
  }
}

int main(int argc, char* argv[]) {
  Usage(argc, argv);
  std::ifstream inputfile(argv[1]);
  if (!inputfile.is_open()) {
    std::cout << "Error al abrir el archivo " << argv[1] << "." << std::endl;
    return 1;
  }
  std::ofstream outputfile(argv[2]);
  Rational first_number, second_number;
  while (inputfile >> first_number >> second_number) {
    outputfile << first_number << " + " << second_number << " = "
               << first_number + second_number << std::endl
               << first_number << " - " << second_number << " = "
               << first_number - second_number << std::endl
               << first_number << " * " << second_number << " = "
               << first_number * second_number << std::endl
               << first_number << " / " << second_number << " = "
               << first_number / second_number << std::endl;
  }
  inputfile.close();
  outputfile.close();
  return 0;
}
