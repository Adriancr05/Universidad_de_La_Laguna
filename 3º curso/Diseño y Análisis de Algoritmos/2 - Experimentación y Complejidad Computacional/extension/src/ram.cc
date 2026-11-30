/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 *
 * @author Adrián Castro Rodríguez
 *         Román Gómez Delgado
 * @since Feb 24 2026
 * @desc Implementación de la Unidad Central (RAM).
 *       Gestiona el ciclo de instrucción Fetch-Execute y centraliza el
 *       acceso a los componentes de memoria, aritmética y periféricos.
 */

#include <stdexcept>
#include <string>

#include "../include/ram.h"

Ram::Ram(const std::vector<Instruction*>& program, InputUnit* input, OutputUnit* output, size_t data_size)
  : ip_(0),
    counter_(0),
    halted_(false),
    memory_(program),
    data_memory_(data_size),
    input_unit_(input),
    output_unit_(output) {
}

void Ram::halt() {
  halted_ = true;
}

void Ram::incrementIP() {
  ip_++;
}

void Ram::setIP(int new_val) {
  ip_ = new_val;
}

int Ram::getIP() const {
  return ip_;
}

int Ram::getCounter() const {
  return counter_;
}

ProgramMemory& Ram::getProgramMemory() {
  return memory_;
}

ControlUnit& Ram::getALU() {
  return alu_;
}

DataMemory& Ram::getDataMemory() {
  return data_memory_;
}

const TapeCell& Ram::getFromInput() {
  return input_unit_->read();
}

void Ram::sendToOutput(const TapeCell& val) {
  output_unit_->write(val);
}

void Ram::execute() {
  while (!halted_) {
    Instruction* current_instr = memory_.getInstruction(ip_);
    if (current_instr != nullptr) {
      try {
        current_instr->execute(*this);
      } catch (const std::exception& e) {
        throw std::runtime_error("Línea " + std::to_string(current_instr->getLine()) + " (" +
                                 current_instr->getText() + "). Error: " + e.what());
      }
      counter_++;
    } else {
      halted_ = true;
    }
  }
}
