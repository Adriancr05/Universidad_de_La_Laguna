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
 * Archivo alphabet.cc: programa de implementación de la clase Alphabet.
 * Contiene la implementación de la clase Alphabet.
 */

#include "alphabet.h"

/**
 * @brief Constructor por defecto de la clase Alphabet.
 */
Alphabet::Alphabet() : alphabet_() {}

/**
 * @brief Constructor que inicializa el alfabeto a partir de una cadena de caracteres.
 * @param alphabet Cadena que contiene los símbolos del alfabeto.
 */
void Alphabet::AddSymbol(const char symbol) {
  if (symbol == '&') {
    std::cerr << "El símbolo '&' es utilizado para represenatar la cadena vacía." << std::endl;
    exit(1);
  }
  alphabet_.insert(symbol);
}

/**
 * @brief Devuelve el conjunto de símbolos del alfabeto.
 * @return Referencia constante al conjunto de caracteres que conforman el alfabeto.
 */
const std::set<char>& Alphabet::get_alphabet() const {
  return alphabet_;
}

/**
 * @brief Sobrecarga del operador de entrada para leer un alfabeto desde un flujo de entrada.
 * @param is Flujo de entrada (input stream).
 * @param alphabet Referencia al objeto Alphabet que se rellenará con los símbolos leídos.
 * @return Referencia al flujo de entrada modificado.
 */
std::istream& operator>>(std::istream& is, Alphabet& alphabet) {
  char symbol;
  while (is >> symbol) {
    if (symbol == '&') {
      std::cerr << "El símbolo '&' es utilizado para represenatar la cadena vacía." << std::endl;
      exit(1);
    }
    alphabet.AddSymbol(symbol);
  }
  return is;
}
