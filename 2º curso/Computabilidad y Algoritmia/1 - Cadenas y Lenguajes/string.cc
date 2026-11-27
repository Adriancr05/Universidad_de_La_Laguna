// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Computabilidad y Algoritmia
// Curso: 2º
// Práctica 2: Cadenas y lenguajes
// Autor: Adrián Castro Rodríguez
// Correo: alu0101649931@ull.edu.es
// Fecha: 17/09/2024
// Archivo string.cc: programa de implementación de las funciones de string.h.
// Contiene la implementación de las funciones de string.h

#include "string.h"

// Invierte una cadena
std::string Reverse(const std::string& string) {
  std::string reverse_string = "";
  for (int i = string.length() - 1; i >= 0; i--) {
    reverse_string += string[i];
  }
  return reverse_string;
}

// Crea un lenguaje con todos los prefijos de una cadena
Language Prefixes(const std::string& stringg) {
  Language prefixes;
  prefixes.Insert("&");
  for (int i = 1; i <= stringg.length(); i++) {
    prefixes.Insert(stringg.substr(0, i));
  }
  return prefixes;
}

// Crea un lenguaje con todos los sufijos de una cadena
Language Suffixes(const std::string& stringg) {
  Language suffixes;
  suffixes.Insert("&");
  for (int i = stringg.length() - 1; i >= 0; i--) {
    suffixes.Insert(stringg.substr(i));
  }
  return suffixes;
}
