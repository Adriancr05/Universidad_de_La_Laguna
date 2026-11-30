/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 * Práctica 4 - Experimentación con Programación Dinámica
 *
 * @author Adrián Castro Rodríguez
 * @author Román Gómez Delgado
 * @since Mar 17 2026
 */

#include "../include/utils/tools.h"

int main(int argc, char* argv[]) {
  args options;
  try {
    options = parse_args(argc, argv);
    if (options.show_help) {
      show_help();
      return 0;
    }
    execute_scheduling(options);
  } catch (const std::exception& exception) {
    std::cerr << exception.what() << std::endl;
    return 1;
  }
}
