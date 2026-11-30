/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 * Práctica 5 - MS-CFLP-CI
 *
 * @author Adrián Castro Rodríguez
 * @since Apr 28 2026
 */

#include "../../include/utils/tools.h"

// Displays the program usage instructions and available parameters.
void show_help() {
  std::cout << "./MS-CFLP_CI tests/wlpXX.dzn [--greedy | --grasp | --gvns]" << std::endl;
}

// Parses command-line arguments and returns an args structure with the options.
args parse_args(int argc, char* argv[]) {
  args options;
  if (argc == 2 && (std::string(argv[1]) == "--help" || std::string(argv[1]) == "-h")) {
    options.show_help = true;
    return options;
  }
  if (argc < 2 || argc > 3) {
    throw std::invalid_argument("Incorrect number of parameters. Use --help for more information.");
  }
  options.filename = argv[1];
  if (argc == 3) {
    if (std::string(argv[2]) == "--greedy") options.algorithm = 0;
    else if (std::string(argv[2]) == "--grasp") options.algorithm = 1;
    else if (std::string(argv[2]) == "--gvns") options.algorithm = 2;
    else throw std::invalid_argument("Unknown parameter: " + std::string(argv[3]));
  }
  return options;
}

// Executes the given algorithm to solve the given instance.
void execute_ms_cflp_ci(args options) {
  CFLPInstance* instance = new CFLPInstance(options.filename);
  Algorithm* algorithm = nullptr;
  switch (options.algorithm) {
    case 0: algorithm = new GreedyCFLP(); break;
    case 1: algorithm = new GRASP_CFLP(); break;
    default: algorithm = new GVNS_CFLP(); break;
  }

  Chronometer chrono;
  chrono.start();
  Solution* raw_solution = algorithm->solve(instance);
  chrono.stop();

  const auto* solution = dynamic_cast<const CFLPSolution*>(raw_solution);
  if (solution->check_solution(instance)) solution->print(chrono.get_time());

  delete algorithm;
  delete solution;
  delete instance;
}
