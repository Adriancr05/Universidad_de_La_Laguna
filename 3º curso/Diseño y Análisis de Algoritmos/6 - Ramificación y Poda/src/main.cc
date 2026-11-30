/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 * Práctica 6 - Branch & Bound
 *
 * @author Adrián Castro Rodríguez
 * @since May 12 2026
 */

#include "../include/utils/tools.h"

int main(int argc, char* argv[]) {
  try { 
    args options = parse_args(argc, argv);
    if (options.show_help) { show_help(); return 0; }
    execute_b_and_b(options);
    return 0;
  } catch (const std::exception& exception) {
    std::cerr << exception.what() << std::endl;
    return 1;
  }
}
