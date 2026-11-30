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

#include <string>
#include <iostream>

#include "../include/scheduling.h"
#include "../include/scheduling_instance.h"
#include "../include/scheduling_solution.h"

struct args {
  bool show_help = false;
  bool debug = false;
  std::string filename = "";
};

void show_help();
void execute_scheduling(args);
args parse_args(int, char* []);

#endif  // TOOLS_H
