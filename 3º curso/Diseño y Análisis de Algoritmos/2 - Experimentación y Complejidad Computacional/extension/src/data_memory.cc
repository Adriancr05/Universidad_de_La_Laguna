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

#include <iostream>
#include <stdexcept>
#include <string>

DataMemory::DataMemory(size_t size) : registers_(size) {
  for (size_t i = 0; i < size; ++i) {
    registers_[i] = new RegisterInt();
  }
}

DataMemory::~DataMemory() {
  for (auto* reg : registers_) {
    delete reg;
  }
}

void DataMemory::checkRegister(int index) const {
  if (index < 0 || index >= static_cast<int>(registers_.size())) {
    throw std::runtime_error("El registro R" + std::to_string(index) +
      " no existe (la memoria de datos tiene R0-R" + std::to_string(registers_.size() - 1) + ")");
  }
}

int DataMemory::read(int index, int position) const {
  checkRegister(index);
  Register* reg = registers_[index];
  if (auto* vecReg = dynamic_cast<RegisterVector*>(reg)) {
    if (position == -1) {
      throw std::runtime_error("R" + std::to_string(index) +
        " es un vector: indica la posición, por ejemplo " + std::to_string(index) + "[0]");
    }
    if (position < 0 || position >= static_cast<int>(vecReg->size())) {
      throw std::runtime_error("La posición " + std::to_string(position) + " está fuera del vector R" +
        std::to_string(index) + " (tamaño " + std::to_string(vecReg->size()) + ")");
    }
    return vecReg->getValue(position);
  }
  if (position != -1) {
    throw std::runtime_error("R" + std::to_string(index) + " no es un vector y se intenta indexar");
  }
  return reg->getValue();
}

void DataMemory::write(int value, int index, int position) {
  checkRegister(index);
  if (position == -1) {
    // Guardar un número en un registro que contenía un vector lo convierte en registro entero
    if (dynamic_cast<RegisterVector*>(registers_[index])) {
      setRegister(new RegisterInt(), index);
    }
    registers_[index]->setValue(value);
    return;
  }
  if (index == 0) {
    throw std::runtime_error("El acumulador R0 no puede ser un vector");
  }
  if (position < 0) {
    throw std::runtime_error("Posición negativa en el vector R" + std::to_string(index));
  }
  // Los vectores son de tamaño dinámico: crecen al escribir en una posición nueva
  auto* vecReg = dynamic_cast<RegisterVector*>(registers_[index]);
  if (vecReg == nullptr) {
    vecReg = new RegisterVector();
    setRegister(vecReg, index);
  }
  if (position >= static_cast<int>(vecReg->size())) {
    vecReg->resize(position + 1);
  }
  vecReg->setValue(value, position);
}

int DataMemory::getAccumulator() const {
  return read(0);
}

void DataMemory::setAccumulator(int value) {
  write(value, 0);
}

Register* DataMemory::getRegister(int index) const {
  checkRegister(index);
  return registers_[index];
}

void DataMemory::setRegister(Register* reg, int index) {
  checkRegister(index);
  if (registers_[index] != reg) {
    delete registers_[index];
    registers_[index] = reg;
  }
}
