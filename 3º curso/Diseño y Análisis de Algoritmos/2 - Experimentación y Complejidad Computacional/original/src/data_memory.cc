/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 *
 * @author Adrián Castro Rodríguez
 *         Román Gómez Delgado
 * @since Feb 24 2026
 * @desc Implementación de la Memoria de Datos.
 *       Proporciona los métodos para la gestión de registros y el acceso
 *       especializado al acumulador, garantizando la seguridad mediante
 *       comprobación de rangos.
 */

#include "../include/data_memory.h"

DataMemory::DataMemory(size_t size) : registers_(size) {}

void DataMemory::checkIndex(int index) const {
  if (index < 0 || index >= static_cast<int>(registers_.size())) {
    throw std::runtime_error("El registro R" + std::to_string(index) +
      " no existe (la memoria de datos tiene R0-R" + std::to_string(registers_.size() - 1) + ")");
  }
}

int DataMemory::read(int index) const {
  checkIndex(index);
  return registers_[index].getValue();
}

void DataMemory::write(int index, int value) {
  checkIndex(index);
  registers_[index].setValue(value);
}

int DataMemory::getAccumulator() const {
  return read(0);
}

void DataMemory::setAccumulator(int value) {
  write(0, value);
}
