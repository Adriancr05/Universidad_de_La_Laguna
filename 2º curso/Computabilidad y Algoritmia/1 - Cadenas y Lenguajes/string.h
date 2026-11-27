// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Computabilidad y Algoritmia
// Curso: 2º
// Práctica 2: Cadenas y lenguajes
// Autor: Adrián Castro Rodríguez
// Correo: alu0101649931@ull.edu.es
// Fecha: 17/09/2024
// Archivo string.h: programa de declaración de las funciones relacionadas con
// las cadenas.
// Contiene la declaración  de las funciones relacionadas con las cadenas.

#pragma once

#include <string>

#include "language.h"

std::string Reverse(const std::string& string);
Language Prefixes(const std::string& stringg);
Language Suffixes(const std::string& stringg);
