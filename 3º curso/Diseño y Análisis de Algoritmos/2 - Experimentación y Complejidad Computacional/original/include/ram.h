/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 *
 * @author Adrián Castro Rodríguez
 *         Román Gómez Delgado
 * @since Feb 24 2026
 * @desc Unidad Central de la Máquina RAM.
 *       Coordina el ciclo de ejecución (Fetch-Decode-Execute), integrando
 *       la memoria de programa, la memoria de datos, la unidad de control
 *       y las unidades de entrada/salida (cintas).
 */

#ifndef RAM_H
#define RAM_H

#include <vector>
#include <cstddef>

#include "tape.h"
#include "memory.h"
#include "data_memory.h"
#include "control_unit.h"

class Instruction;

class Ram {
 public:
  Ram(const std::vector<Instruction*>&, InputUnit*, OutputUnit*, size_t = 32);
  ~Ram() = default;
  void halt();
  void execute();
  void setIP(int);
  int getIP() const;
  void incrementIP();
  ControlUnit& getALU();
  int getFromInput();
  void sendToOutput(int);
  DataMemory& getDataMemory();
  ProgramMemory& getProgramMemory();
 private:
  int ip_;
  bool halted_;
  ControlUnit alu_;
  ProgramMemory memory_;
  DataMemory data_memory_;
  InputUnit* input_unit_;
  OutputUnit* output_unit_;
};

#endif  // RAM_H
