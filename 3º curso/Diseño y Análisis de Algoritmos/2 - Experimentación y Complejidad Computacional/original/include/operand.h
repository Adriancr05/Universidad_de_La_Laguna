/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 *
 * @author Adrián Castro Rodríguez
 *         Román Gómez Delgado
 * @since Feb 24 2026
 * @desc Gestión de operandos y modos de direccionamiento.
 *       Define la estructura de los operandos y los tres modos de acceso
 *       a memoria: inmediato (=), directo e indirecto (*).
 */

#ifndef OPERAND_H
#define OPERAND_H

#include <string>

enum class AddressingMode {
  IMMEDIATE,
  DIRECT,
  INDIRECT
};

std::string modeToString(AddressingMode);

class Operand {
 public:
  Operand(int = 0, AddressingMode = AddressingMode::DIRECT);
  int getValue() const;
  void setValue(int);
  AddressingMode getMode() const;
  void setMode(AddressingMode);
 private:
  int value_;
  AddressingMode mode_;
};

#endif  // OPERAND_H
