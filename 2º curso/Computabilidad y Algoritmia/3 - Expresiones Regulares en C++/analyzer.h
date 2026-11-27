// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Computabilidad y Algoritmia
// Curso: 2º
// Práctica 4: Expresiones regulares en C++
// Autor: Adrián Castro Rodríguez
// Correo: alu0101649931@ull.edu.es
// Fecha: 08/10/2024
// Archivo analyzer.h: programa de declaración de la clase Analyzer.
// Contiene la declaración de la clase Analyzer.

#pragma once

#include <vector>
#include <string>
#include <sstream>
#include <regex>

class Analyzer {
 public:
  Analyzer(const std::string& file);
  std::string Description() const;
  std::vector<std::vector<std::string>> Variables() const;
  std::vector<int> VariablesNumber() const;
  std::vector<std::vector<std::string>> Statements() const;
  std::vector<int> StatementsNumber() const;
  bool IsThereMain() const;
  std::vector<std::vector<std::string>> MultilineComments() const;
  std::vector<std::vector<std::string>> SingleLineComments() const;
 private:
  std::string file_;
};
