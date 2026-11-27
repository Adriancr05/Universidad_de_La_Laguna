// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Computabilidad y Algoritmia
// Curso: 2º
// Práctica 2: Cadenas y lenguajes
// Autor: Adrián Castro Rodríguez
// Correo: alu0101649931@ull.edu.es
// Fecha: 17/09/2024
// Archivo language.cc: programa de implementación de la clase Language.
// Contiene la implementación de la clase Language.

#include "language.h"

// Constructor por defecto
Language::Language() : language_() {}

// Getter de language_
const std::set<std::string>& Language::get_language() const {
  return language_;
}

// Insertar nuevas cadenas al lenguage
void Language::Insert(std::string new_string) {
  language_.insert(new_string);
}

// Sobrecarga del operador de salida en orden de longitud
std::ostream& operator<<(std::ostream& os, const Language& language) {
  std::vector<std::string> vector_language;
  for (const std::string& stringg : language.get_language()) {
    vector_language.push_back(stringg);
  }
  std::sort(vector_language.begin(), vector_language.end(), [](const std::string& a, const std::string& b) {
    return a.size() < b.size();
  });
  os << '{';
  for (int i = 0; i < vector_language.size(); i++) {
    os << vector_language[i];
    if (i != vector_language.size() - 1) {
      os << ", ";
    }
  }
  os << '}';
  return os;
}
