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

#ifndef TOOLS_H
#define TOOLS_H

#include <string>
#include <iostream>
#include <stdexcept>

#include "chronometer.h"
#include "../factory/algorithm_factory.h"
#include "../instance/scheduling_instance.h"
#include "../solution/scheduling_solution.h"

// Stores command-line arguments including file paths and debug flags.
struct args {
  bool show_help = false;
  bool debug = false;
  std::string filename = "";  
  std::string algorithm = "";   
};

void show_help();
void execute_scheduling(args options);
args parse_args(int argc, char* argv[]);

#endif  // TOOLS_H