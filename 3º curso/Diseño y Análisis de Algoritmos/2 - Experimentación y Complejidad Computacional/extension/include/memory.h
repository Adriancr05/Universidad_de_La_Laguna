/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 *
 * @author Adrián Castro Rodríguez
 *         Román Gómez Delgado
 * @since Feb 24 2026
 * @desc Memoria de Programa de la Máquina RAM.
 *       Almacena y gestiona el conjunto de instrucciones del programa cargado,
 *       permitiendo el acceso secuencial y por saltos mediante índices.
 */

#ifndef MEMORY_H
#define MEMORY_H

#include <vector>

#include "instruction.h"

class Instruction;

class ProgramMemory {
 public:
  ProgramMemory(const std::vector<Instruction*>&);
  ProgramMemory(ProgramMemory*);
  Instruction* getInstruction(size_t) const;
 private:
  std::vector<Instruction*> memory_;
};

#endif  // MEMORY_H
