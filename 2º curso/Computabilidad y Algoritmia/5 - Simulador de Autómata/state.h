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
 * Archivo state.h: programa de declaración de la clase State.
 * Contiene la declaración de la clase State.
 */

#pragma once

#include <iostream>
#include <map>
#include <cstdlib>     // exit()

class State {
public:
  State();
  State(const int label, bool is_final, const std::multimap<char, int>& transitions);
  int get_label() const;
  bool get_is_final() const;
  const std::multimap<char, int>& get_transitions() const;
private:
  int label_;
  bool is_final_;
  std::multimap<char, int> transitions_;
};

std::istream& operator>>(std::istream& is, State& state);
