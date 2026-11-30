/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 *
 * @author Adrián Castro Rodríguez
 *         Román Gómez Delgado
 * @since Feb 24 2026
 * @desc Implementación de la clase Operand.
 *       Define la lógica para la gestión de valores y modos de
 *       direccionamiento, incluyendo herramientas de depuración para
 *       la representación textual de los mismos.
 */

#include "operand.h"

std::string modeToString(AddressingMode mode) {
  switch (mode) {
    case AddressingMode::IMMEDIATE: return "IMMEDIATE (=)";
    case AddressingMode::DIRECT:    return "DIRECT";
    case AddressingMode::INDIRECT:  return "INDIRECT (*)";
    default:                        return "UNKNOWN";
  }
}

Operand::Operand(int val, AddressingMode m) : value_(val), mode_(m) {}

int Operand::getValue() const {
  return value_;
}

AddressingMode Operand::getMode() const {
  return mode_;
}

void Operand::setValue(int val) {
  value_ = val;
}

void Operand::setMode(AddressingMode m) {
  mode_ = m;
}
