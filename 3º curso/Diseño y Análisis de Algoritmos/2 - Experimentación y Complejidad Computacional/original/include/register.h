/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 *
 * @author Adrián Castro Rodríguez
 *         Román Gómez Delgado
 * @since Feb 24 2026
 * @desc Representación de un registro individual de la Máquina RAM.
 *       Define la unidad mínima de almacenamiento de datos, permitiendo
 *       operaciones de acceso, modificación y reinicio del valor contenido.
 */

#ifndef REGISTER_H
#define REGISTER_H

class Register {
 public:
  Register() : value_(0) {}
  void setValue(int val) { value_ = val; }
  int getValue() const { return value_; }
  void reset() { value_ = 0; }
 private:
  int value_;
};

#endif  // REGISTER_H
