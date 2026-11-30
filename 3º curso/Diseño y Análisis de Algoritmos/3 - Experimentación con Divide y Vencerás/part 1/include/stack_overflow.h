/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 * Práctica 3 - Experimentación con Divide y Vencerás
 *
 * @author Adrián Castro Rodríguez
 * @author Román Gómez Delgado
 * @since Feb 24 2026
 */

#ifndef STACK_OVERFLOW
#define STACK_OVERFLOW

#include <string>
#include <stdexcept>

const int MAX_DEPTH = 20000;

class StackOverflowException : public std::runtime_error {
 public:
  explicit StackOverflowException(const std::string& msg) : std::runtime_error(msg) {}
};

#endif  // STACK_OVERFLOW