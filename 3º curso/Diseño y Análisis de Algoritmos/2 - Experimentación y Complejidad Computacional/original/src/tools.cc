/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 *
 * @author Adrián Castro Rodríguez
 *         Román Gómez Delgado
 * @since Feb 24 2026
 * @desc Archivo de implementación de las funciones necesarias para el main.
 */

#include "../include/tools.h"

std::tuple<std::string, std::string, std::string> parse_args(int argc, char* argv[]) {
  if (argc != 4) {
    throw std::invalid_argument("Número de parámetros incorrecto.\n\
      Uso: ./ram_sim <RAM program> <input file> <output file>");
  }
  return std::make_tuple(argv[1], argv[2], argv[3]);
}

void run(std::tuple<std::string, std::string, std::string> filenames) {
  OutputUnit output_tape;
  std::vector<Instruction*> program;
  try {
    Parser parser;
    program = parser.parse(std::get<0>(filenames));
    InputUnit input_tape(std::get<1>(filenames));
    Ram machine(program, &input_tape, &output_tape, 32);
    machine.execute();
  } catch (const std::exception&) {
    // Requisito 10: también ante un error se vuelca la cinta de salida en el fichero
    output_tape.printTape(std::get<2>(filenames));
    for (Instruction* instruction : program) delete instruction;
    throw;
  }
  output_tape.printTape(std::get<2>(filenames));
  for (Instruction* instruction : program) delete instruction;
  std::cout << "El programa " << std::get<0>(filenames) << " se ejecutó correctamente" << std::endl
            << "Los resultados se encuentran en " << std::get<2>(filenames) << std::endl;
}
