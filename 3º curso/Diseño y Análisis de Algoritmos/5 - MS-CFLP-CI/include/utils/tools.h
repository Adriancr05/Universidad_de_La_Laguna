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

#ifndef TOOLS_H
#define TOOLS_H

#include <string>
#include <iostream>

#include "chronometer.h"
#include "../algorithm/gvns_cflp.h"
#include "../algorithm/grasp_clfp.h"
#include "../algorithm/greedy_cflp.h"

// Stores command-line arguments including file paths and debug flags.
struct args {
  int algorithm = 2;   
  bool show_help = false;
  std::string filename = "";  
};

void show_help();
void execute_ms_cflp_ci(args);
args parse_args(int, char*[]);

#endif  // TOOLS_H
