// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Computabilidad y Algoritmia
// Curso: 2º
// Práctica 2: Cadenas y lenguajes
// Autor: Adrián Castro Rodríguez
// Correo: alu0101649931@ull.edu.es
// Fecha: 17/09/2024
// Archivo main.cc: programa cliente.
// Contiene la función main del proyecto que usa las clases Alphabet y Language
// además de las funciones del archivo string.h. Depende del opcode utilizado
// el programa ejecuta una función diferente.

#include <fstream>
#include <cstdlib>     // exit

#include "alphabet.h"
#include "language.h"
#include "string.h"

void Usage(int argc, char* argv[]) {
  if (argc != 4) {
    if (argc == 2) {
      std::string parameter = argv[1];
      if (parameter == "--help") {
        std::cout << "Modo de empleo: " << argv[0] << " filein.txt fileout.txt opcode" << std::endl
                  << "Opcodes: Alfabeto, Longitud, Inversa, Prefijos y Sufijos." << std::endl;
        exit(0);
      }
    }
    std::cout << "Modo de empleo: " << argv[0] << " filein.txt fileout.txt opcode" << std::endl
              << "Pruebe ’./p02_strings --help’ para más información." << std::endl;
    exit(0);
  }
}

int main(int argc, char* argv[]) {
  Usage(argc, argv);
  std::string filein = argv[1], fileout = argv[2], opcode = argv[3];
  std::ifstream input(filein);
  if (!input.is_open()) {
    std::cout << "No se pudo abrir el archivo." << std::endl;
    return 1;
  }
  std::ofstream output(fileout);
  if (!output.is_open()) {
    std::cout << "No se pudo abrir el archivo." << std::endl;
    return 1;
  }
  if (opcode == "Alfabeto") {
    std::string stringg;
    Alphabet alphabet;
    while (input >> stringg >> alphabet) {
      output << alphabet << std::endl;
    }
  } else if (opcode == "Longitud") {
    std::string stringg;
    Alphabet alphabet;
    while (input >> stringg >> alphabet) {
      output << stringg.length() << std::endl;
    }
  } else if (opcode == "Inversa") {
    std::string stringg;
    Alphabet alphabet;
    while (input >> stringg >> alphabet) {
      output << Reverse(stringg) << std::endl;
    }
  } else if (opcode == "Prefijos") {
    std::string stringg;
    Alphabet alphabet;
    while (input >> stringg >> alphabet) {
      output << Prefixes(stringg) << std::endl;
    }
  } else if (opcode == "Sufijos") {
    std::string stringg;
    Alphabet alphabet;
    while (input >> stringg >> alphabet) {
      output << Suffixes(stringg) << std::endl;
    }
  }
  input.close();
  output.close();
  return 0;
}
