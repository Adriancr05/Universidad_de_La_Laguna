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
 * Archivo automaton.h: programa de declaración de la clase Automaton.
 * Contiene la declaración de la clase Automaton.
 */

#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <set>
#include <sstream>     // std::istream()
#include <cstdlib>     // exit()

#include "alphabet.h"
#include "state.h"

class Automaton {
 public:
  Automaton();
  Automaton(const std::string& input);
  bool CheckString(const std::string& stringg);
 private:
  int initial_state_;
  Alphabet alphabet_;
  std::set<int> final_states_;
  std::vector<State> states_;
  bool BelongingToAlphabet(const char symbol) const;
  bool IsAccepted(const std::set<int>& states) const;
  std::set<int> EpsilonClosure(const std::set<int>& states) const;
  std::set<int> Transition(const std::set<int>& states, const char symbol) const;
};

std::istream& operator>>(std::istream& is, Automaton& automaton);
