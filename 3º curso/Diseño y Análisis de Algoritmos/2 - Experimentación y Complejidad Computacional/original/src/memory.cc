/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 *
 * @author Adrián Castro Rodríguez
 *         Román Gómez Delgado
 * @since Feb 24 2026
 * @desc Implementación de la Memoria de Programa.
 *       Gestiona el almacenamiento y acceso al vector de instrucciones,
 *       permitiendo la recuperación de las mismas mediante el puntero de
 *       instrucción durante el ciclo de ejecución.
 */

#include "../include/memory.h"

ProgramMemory::ProgramMemory(const std::vector<Instruction*>& code) : memory_(code) {}

ProgramMemory::ProgramMemory(ProgramMemory* program) {
  if (program != nullptr) {
    memory_ = program->memory_;
  }
}

Instruction* ProgramMemory::getInstruction(size_t index) const {
  if (index < memory_.size()) {
    return memory_[index];
  }
  return nullptr;
}
