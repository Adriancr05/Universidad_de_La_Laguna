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

#include <tuple>
#include <string>
#include <iostream>

#include "ram.h"
#include "parser.h"

void run(std::tuple<std::string, std::string, std::string>);
std::tuple<std::string, std::string, std::string> parse_args(int, char* []);
