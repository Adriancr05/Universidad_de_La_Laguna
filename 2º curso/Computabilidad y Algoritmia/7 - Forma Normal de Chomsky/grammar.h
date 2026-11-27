/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Asignatura: Computabilidad y Algoritmia
 * Curso: 2º
 * Práctica 8: Gramáticas en Forma Normal de Chomsky
 * Autor: Adrián Castro Rodríguez
 * Correo: alu0101649931@ull.edu.es
 * Fecha: 5/11/2024
 * Archivo grammar.h: programa de declaración de la clase Grammar.
 * Contiene la declaración de la clase Grammar.
 */

#pragma once

#include <iostream>
#include <string>
#include <set>
#include <map>
#include <cstdlib>     // exit()

class Grammar {
public:
  Grammar();
  Grammar(const std::set<char>& terminals,
          const std::set<char>& non_terminals,
          const std::multimap<char, std::string>& productions);
  const std::set<char>& get_terminals() const;
  const std::set<char>& get_non_terminals() const;
  const std::multimap<char, std::string>& get_productions() const;
  void CNF();
private:
  std::set<char> terminals_;
  std::set<char> non_terminals_;
  std::multimap<char, std::string> productions_;
  const char NewNonTerminal() const;
};

std::istream& operator>>(std::istream& is, Grammar& grammar);
std::ostream& operator<<(std::ostream& os, const Grammar& grammar);
