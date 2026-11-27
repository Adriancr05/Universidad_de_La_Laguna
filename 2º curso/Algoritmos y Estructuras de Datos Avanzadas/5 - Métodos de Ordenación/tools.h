#pragma once

#include <string>
#include <fstream>
#include <iostream>
#include <stdexcept>

#include "Sequence.h"
#include "SortMethod.h"

struct args {
  bool show_help = false;
  double alpha = 0.0;
  unsigned ord = 0;
  unsigned init = 0;
  unsigned size = 0;
  std::string file = "";
};

void show_help() {
  std::cout << "./sort -init <i> [f] -size <s> -ord <m> [-trace <y|n>]" << std::endl;
  std::cout << "-init <i> [f], indica la forma de introducir los datos de la secuencia." << std::endl;
  std::cout << "    i = manual." << std::endl;
  std::cout << "    i = random." << std::endl;
  std::cout << "    i = file, f = nombre del fichero de entrada." << std::endl;
  std::cout << "-size <s>, s es el tamaño de la secuencia." << std::endl;
  std::cout << "-ord <m>, m es el código que identifica un método de ordenación." << std::endl;
  std::cout << "    1     - Inserción." << std::endl;
  std::cout << "    2     - Sacudida." << std::endl;
  std::cout << "    3     - QuickSort." << std::endl;
  std::cout << "    4     - HeapSort." << std::endl;
  std::cout << "    5 <α> - ShellSort, donde α es la constante de reducción con 0 < α < 1." << std::endl;
  std::cout << "-trace <y|n>, indica si se muestra o no la traza durante la ejecución." << std::endl;
}

template <class Key>
void read(staticSequence<Key>& s, const unsigned init, const std::string& file) {
  if (init == 0) {
    std::cout << "Introduzca el vector a ordenar: ";
    std::cin >> s;
  } else if (init == 2) {
    std::ifstream ifs(file);
    if (!ifs.is_open()) throw std::invalid_argument("Error al abrir el archivo " + file);
    ifs >> s;
  }
}

args parse_args(int argc, char* argv[]) {
  args options;
  std::vector<std::string> args_list(argv, argv + argc);
  if (argc == 2 && args_list[1] == "--help") {
    options.show_help = true;
    return options;
  }
  if (argc < 7 || argc > 11) {
    throw std::invalid_argument("Número de parámetros incorrecto, introduzca ./sort --help para más información");
  }
  for (int i = 1; i < argc; i++) {
    if (args_list[i] == "-init") {
      if (args_list[++i] == "manual") options.init = 0;
      else if (args_list[i] == "random") options.init = 1;
      else if (args_list[i] == "file") {
        options.init = 2;
        options.file = args_list[++i];
      } else throw std::invalid_argument("Parámetro incorrecto para la opción -init");
    } else if (args_list[i] == "-size") {
      try {
        options.size = std::stoul(args_list[++i]);
      } catch (...) {
        throw std::invalid_argument("Parámetro incorrecto para la opción -size");
      }
    } else if (args_list[i] == "-ord") {
      try {
        options.ord = std::stoul(args_list[++i]);
      } catch (...) {
        throw std::invalid_argument("Parámetro incorrecto para la opción -ord");
      }
      if (options.ord == 5) {
        try {
          options.alpha = std::stod(args_list[++i]);
        } catch (...) {
          throw std::invalid_argument("Parámetro incorrecto para la opción -ord 5");
        }
      }
      if (options.ord < 1 || options.ord > 5) throw std::invalid_argument("Parámetro incorrecto para la opción -ord");
    } else if (args_list[i] == "-trace") {
      if (args_list[++i] == "y") trace = true;
      else if (args_list[i] == "n") trace = false;
      else throw std::invalid_argument("Parámetro incorrecto para la opción -trace");
    } else {
      throw std::invalid_argument("Parámetro desconocido: " + args_list[i]);
    }
  }
  return options;
}
