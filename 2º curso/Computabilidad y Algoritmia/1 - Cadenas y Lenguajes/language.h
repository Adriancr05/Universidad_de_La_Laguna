// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Computabilidad y Algoritmia
// Curso: 2º
// Práctica 2: Cadenas y lenguajes
// Autor: Adrián Castro Rodríguez
// Correo: alu0101649931@ull.edu.es
// Fecha: 17/09/2024
// Archivo language.h: programa de declaración de la clase Language.
// Contiene la declaración de la clase Language.

#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>     // std::sort
#include <set>

class Language {
 public:
  Language();
  const std::set<std::string>& get_language() const;
  void Insert(std::string new_string);
 private:
  std::set<std::string> language_;
};

std::ostream& operator<<(std::ostream& os, const Language& language);
