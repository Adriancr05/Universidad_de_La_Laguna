/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Asignatura: Algortimos y Estructuras de Datos Avanzadas
 * Curso: 2º
 * Práctica 6: Implementación del TDA Árbol
 * Autor: Adrián Castro Rodríguez
 * Correo: alu0101649931@ull.edu.es
 * Fecha: 29/04/2025
 * Archivo nif.cc: contiene la implementación de la clase nif.
 */

#include "nif.h"

// Constructor
nif::nif(const long n) : n_(n) {}

// Operador de cambio de tipo a long
nif::operator long() const { return n_; };

// Sobrecarga del operador de salida
std::ostream& operator<<(std::ostream& os, const nif& n) {
  os << n.n_;
  return os;
}

// Sobrecarga del operador de entrada
std::istream& operator>>(std::istream& is, nif& n) {
  long tmp;
  is >> tmp;
  n = nif(tmp);
  return is;
}
