/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Asignatura: Algortimos y Estructuras de Datos Avanzadas
 * Curso: 2º
 * Práctica 6: Implementación del TDA Árbol
 * Autor: Adrián Castro Rodríguez
 * Correo: alu0101649931@ull.edu.es
 * Fecha: 29/04/2025
 * Archivo tools.h: contiene las declaraciones de las funciones auxiliares del main.
 */

#pragma once

#include <string>
#include <vector>
#include <fstream>
#include "AB.h"
#include "nif.h"

// Estructura con los parámetros necesarios para el funcionamiento del programa
struct args {
  bool show_help = false;
  bool trace = false;
  bool init;
  bool tree;
  long size = 0;
  std::string file = "";
};

void show_help();
void print_menu();
void fill_tree(AB<nif>*&, std::vector<nif>, bool, bool);
args parse_args(int, char**);
std::vector<nif> read(bool, const long, const std::string&);
