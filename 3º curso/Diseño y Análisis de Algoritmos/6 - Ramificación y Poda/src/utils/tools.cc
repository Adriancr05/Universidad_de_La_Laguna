/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 * Práctica 6 - B&B
 *
 * @author Adrián Castro Rodríguez
 * Práctica 6 - Branch & Bound
 */

#include "../../include/utils/tools.h"

// Displays the program usage instructions and available parameters.
void show_help() {
  std::cout << "./BranchAndBound tests/max_div_XX_X <solution size> [-g | --greedy]" << std::endl;
}

// Parses command-line arguments and returns an args structure with the options.
args parse_args(int argc, char* argv[]) {
  args options;
  if (argc == 2 && (std::string(argv[1]) == "--help" || std::string(argv[1]) == "-h")) {
    options.show_help = true;
    return options;
  }
  if (argc < 3 || argc > 4) {
    throw std::invalid_argument("Incorrect number of parameters. Use --help for more information.");
  }
  options.filename = argv[1];
  options.size = std::stoull(argv[2]);
  if (argc == 4) {
    if (std::string(argv[3]) == "-g" || std::string(argv[3]) == "--greedy") options.greedy = true;
    else throw std::invalid_argument("Unknown parameter: " + std::string(argv[3]));
  }
  return options;
}

// Loads instance, runs algorithm, measures time, and prints solution.
void execute_b_and_b(args options) {
  BandBInstance* instance = new BandBInstance(options.filename);
  Algorithm* algorithm = nullptr;
  if (options.greedy) algorithm = new GreedyBandB(options.size);
  else algorithm = new BranchAndBound(options.size);

  Chronometer chrono;
  chrono.start();
  Solution* raw_solution = algorithm->solve(instance);
  chrono.stop();

  const auto* solution = dynamic_cast<const BandBSolution*>(raw_solution);
  solution->print(instance, chrono.get_time(), options.filename.substr(6));

  delete algorithm;
  delete solution;
  delete instance;
}
