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
 * Archivo nif.h: contiene la declaración de clase nif.
 */

#pragma once

#include <iostream>
#include <cstdlib>

class nif {
 public:
  nif(const long n = 10000000 + rand() % 90000000);
  operator long() const;
  friend std::ostream& operator<<(std::ostream& os, const nif& n);
  friend std::istream& operator>>(std::istream& is, nif& n);
 private:
  long n_;
};
