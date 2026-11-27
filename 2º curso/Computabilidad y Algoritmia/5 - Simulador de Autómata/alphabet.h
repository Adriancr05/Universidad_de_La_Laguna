/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Asignatura: Computabilidad y Algoritmia
 * Curso: 2º
 * Práctica 6: Diseño e implementación de un simulador de autómatas finitos
 * Autor: Adrián Castro Rodríguez
 * Correo: alu0101649931@ull.edu.es
 * Fecha: 22/10/2024
 * Archivo alphabet.h: programa de declaración de la clase Alphabet.
 * Contiene la declaración de la clase Alphabet.
 */

#pragma once

#include <iostream>
#include <string>
#include <set>
#include <cstdlib>     // exit()

class Alphabet {
 public:
  Alphabet();
  Alphabet(const std::string& alphabet);
  void AddSymbol(const char symbol);
  const std::set<char>& get_alphabet() const;
 private:
  std::set<char> alphabet_;
};

std::istream& operator>>(std::istream& is, Alphabet& alphabet);
