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

#include "../../include/utils/tools.h"

// Displays the program usage instructions and available parameters.
void show_help() {
  std::cout << "./scheduling <instancia.json> <algoritmo.json> [--debug]\n"
            << "    <instancia.json>  → Ruta al fichero de instancia\n"
            << "    <algoritmo.json>  → Ruta al fichero de configuración del algoritmo\n"
            << "    --debug           → Muestra también la instancia leída\n";
}

// Parses command-line arguments and returns an args structure with the options.
args parse_args(int argc, char* argv[]) {
  args options;
  if (argc == 2 && std::string(argv[1]) == "--help") {
    options.show_help = true;
    return options;
  }
  if (argc < 3 || argc > 4) {
    throw std::invalid_argument("Número de parámetros incorrecto. Use --help para más información.");
  }
  options.filename  = argv[1];
  options.algorithm = argv[2];
  if (argc == 4) {
    if (std::string(argv[3]) == "--debug") options.debug = true;
    else throw std::invalid_argument("Parámetro desconocido: " + std::string(argv[3]));
  }
  return options;
}

// Orchestrates the scheduling process by loading the instance, running the algorithm, and displaying the solution.
void execute_scheduling(args options) {
  SchedulingInstance* instance = nullptr;
  Chronometer chrono;
  try {
    instance = new SchedulingInstance(options.filename);
  } catch (...) {
    throw;
  }

  if (options.debug) std::cout << *instance << std::endl;

  Algorithm* algorithm = AlgorithmFactory::create(options.algorithm, instance);
  chrono.start();
  Solution* raw_solution = algorithm->solve(instance);
  chrono.stop();
  const auto* solution = dynamic_cast<const SchedulingSolution*>(raw_solution);

  if (!solution) {
    delete algorithm;
    delete instance;
    delete raw_solution;
    throw std::runtime_error("La solución obtenida no es válida.");
  }

  solution->print(*instance, chrono.get_time());

  delete algorithm;
  delete solution;
  delete instance;
}