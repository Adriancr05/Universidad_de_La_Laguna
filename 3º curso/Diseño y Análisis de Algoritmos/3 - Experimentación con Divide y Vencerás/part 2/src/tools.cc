/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 * Práctica 3 - Experimentación con Divide y Vencerás
 *
 * @author Adrián Castro Rodríguez
 * @author Román Gómez Delgado
 * @since Feb 24 2026
 */

#include "../include/tools.h"

void show_help() {
  std::cout << "./scheduling <input.json> [--debug]" << std::endl
            << "    <input.json> → Ruta al fichero de instancia\n" << std::endl
            << "    --debug → Muestra también la instancia leída\n" << std::endl;
}

args parse_args(int argc, char* argv[]) {
  args options;
  if (argc == 2 && std::string(argv[1]) == "--help") {
    options.show_help = true;
    return options;
  }
  if (argc > 3) {
    throw std::invalid_argument("Número de parámetros incorrecto, introduzca ./scheduling --help para más información");
  }
  options.filename = argv[1];
  if (argc > 2) {
    if (std::string(argv[2]) == "--debug") options.debug = true;
    else throw std::invalid_argument("Parámetro desconocido: " + std::string(argv[2]));
  }
  return options;
}

void execute_scheduling(args options) {
  SchedulingInstance* instance = nullptr;
  try {
    instance = new SchedulingInstance(options.filename);
  } catch (...) {
    throw;
  }
  if (options.debug) std::cout << *instance << std::endl;
  Scheduling algorithm(instance);
  Solution* raw_solution = algorithm.solve(instance);
  const auto* solution = dynamic_cast<const SchedulingSolution*>(raw_solution);
  if (!solution) {
    delete instance;
    delete raw_solution;
    throw std::runtime_error("La solución obtenida no es válida.");
  }
  solution->print(*instance);
  delete solution;
  delete instance;
}
