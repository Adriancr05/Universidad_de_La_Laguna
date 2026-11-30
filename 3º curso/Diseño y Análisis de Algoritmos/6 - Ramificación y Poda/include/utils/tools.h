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

#ifndef TOOLS_H
#define TOOLS_H

#include <string>
#include <iostream>

#include "chronometer.h"
#include "../algorithm/greedy_b_and_b.h"
#include "../algorithm/branch_and_bound.h"

// Stores command-line arguments including file paths and debug flags.
struct args {
  size_t size = 0;
  bool greedy = false;   
  bool show_help = false;
  std::string filename = "";  
};

void show_help();
void execute_b_and_b(args);
args parse_args(int, char*[]);

#endif  // TOOLS_H
