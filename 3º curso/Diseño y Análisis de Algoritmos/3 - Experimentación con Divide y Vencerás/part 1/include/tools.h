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

#ifndef TOOLS_H
#define TOOLS_H

#include <tuple>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <algorithm>

#include "algorithm.h"
#include "merge_sort.h"
#include "quick_sort.h"
#include "chronometer.h"
#include "stack_overflow.h"
#include "sequence_instance.h"
#include "sequence_solution.h"

struct args {
  bool show_help = false;
  bool mode = false;
  bool output = false;
  int algorithm = 0;
  size_t size = 100;
  std::string filename = "";
};

void show_help();
args parse_args(int, char* []);
void execute_algorithms(const args&);
void execute_both(size_t, std::ostream& = std::cout);
void execute_one(int, size_t, std::ostream& = std::cout);
void execute_debug(int, size_t, std::ostream& = std::cout);
void execute_normal(int, size_t, std::ostream& = std::cout);
void print_simple_table(const std::vector<std::pair<int, std::string>>&, const std::string&, std::ostream&);
void print_comparison_table(const std::vector<std::tuple<int, std::string, std::string>>& data, std::ostream& os);

#endif  // TOOLS_H