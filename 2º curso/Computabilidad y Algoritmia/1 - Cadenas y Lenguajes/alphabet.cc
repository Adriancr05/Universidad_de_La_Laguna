// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Computabilidad y Algoritmia
// Curso: 2º
// Práctica 2: Cadenas y lenguajes
// Autor: Adrián Castro Rodríguez
// Correo: alu0101649931@ull.edu.es
// Fecha: 17/09/2024
// Archivo alphabet.cc: programa de implementación de la clase Alphabet.
// Contiene la implementación de la clase Alphabet.

#include "alphabet.h"

// Constructor por defecto
Alphabet::Alphabet() : alphabet_() {}

// Constructor
Alphabet::Alphabet(const std::string& symbols) {
  for (const char& symbol : symbols) {
    alphabet_.insert(symbol);
  }
}

// Getter de alphabet_
const std::set<char>& Alphabet::get_alphabet() const {
  return alphabet_;
}

// Sobrecarga del operador de entrada
std::istream& operator>>(std::istream& is, Alphabet& alphabet) {
  std::string symbols;
  is >> symbols;
  alphabet = Alphabet(symbols);
  return is;
}

// Sobrecarga del operador de salida
std::ostream& operator<<(std::ostream& os, const Alphabet& alphabet) {
  os << '{';
  for (auto i = alphabet.get_alphabet().begin(); i != alphabet.get_alphabet().end(); i++) {
    os << *i;
    if (std::next(i) != alphabet.get_alphabet().end()) {
      os << ", ";
    }
  }
  os << '}';
  return os;
}
