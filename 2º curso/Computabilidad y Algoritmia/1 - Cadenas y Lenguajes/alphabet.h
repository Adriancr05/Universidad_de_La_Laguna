// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Computabilidad y Algoritmia
// Curso: 2º
// Práctica 2: Cadenas y lenguajes
// Autor: Adrián Castro Rodríguez
// Correo: alu0101649931@ull.edu.es
// Fecha: 17/09/2024
// Archivo alphabet.h: programa de declaración de la clase Alphabet.
// Contiene la declaración de la clase Alphabet.

#pragma once

#include <iostream>
#include <string>
#include <set>

class Alphabet {
 public:
  Alphabet();
  Alphabet(const std::string& alphabet);
  const std::set<char>& get_alphabet() const;
 private:
  std::set<char> alphabet_;
};

std::istream& operator>>(std::istream& is, Alphabet& alphabet);
std::ostream& operator<<(std::ostream& os, const Alphabet& alphabet);
