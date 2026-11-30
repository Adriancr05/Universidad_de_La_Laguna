/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 *
 * @author Adrián Castro Rodríguez
 *         Román Gómez Delgado
 * @since Feb 24 2026
 * @desc Memoria de Datos de la Máquina RAM.
 *       Gestiona el conjunto de registros de la máquina, incluyendo
 *       el acumulador (R0) y permite operaciones de lectura y escritura.
 */

#ifndef DATA_MEMORY_H
#define DATA_MEMORY_H

#include <cstddef>
#include <vector>

#include "register.h"

class DataMemory {
 public:
  DataMemory(size_t = 32);
  ~DataMemory();
  // Sin posición (-1) se usa el registro completo; con posición, el elemento del vector
  int read(int, int = -1) const;
  void write(int, int, int = -1);
  int getAccumulator() const;
  void setAccumulator(int);
  Register* getRegister(int) const;
  void setRegister(Register*, int);
 private:
  std::vector<Register*> registers_;
  void checkRegister(int) const;
};

#endif  // DATA_MEMORY_H
