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

Operand::Operand(int val, AddressingMode m) :
  value_(val),
  mode_(m),
  has_index_(false),
  index_(0),
  index_indirect_(false) {
}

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

void Operand::setIndex(int index, bool indirect) {
  has_index_ = true;
  index_ = index;
  index_indirect_ = indirect;
}

bool Operand::hasIndex() const {
  return has_index_;
}

int Operand::getIndex() const {
  return index_;
}

bool Operand::isIndexIndirect() const {
  return index_indirect_;
}
