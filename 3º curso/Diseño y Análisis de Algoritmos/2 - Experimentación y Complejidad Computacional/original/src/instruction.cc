/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 *
 * @author Adrián Castro Rodríguez
 *         Román Gómez Delgado
 * @since Feb 24 2026
 * @desc Implementación de la jerarquía de instrucciones.
 *       Contiene la lógica detallada para la resolución de operandos
 *       y la ejecución de cada mnemónico sobre los componentes de la RAM.
 */

#include "../include/ram.h"
#include "../include/instruction.h"

int Instruction::resolveValue(Ram& machine) const {
  int val = operand_.getValue();
  switch (operand_.getMode()) {
    case AddressingMode::IMMEDIATE: return val;
    case AddressingMode::DIRECT: return machine.getDataMemory().read(val);
    case AddressingMode::INDIRECT:
      int address = machine.getDataMemory().read(val);
      return machine.getDataMemory().read(address);
  }
  return 0;
}

// LOAD
void LoadInstruction::execute(Ram& machine) {
  int valueToLoad = resolveValue(machine);
  machine.getDataMemory().setAccumulator(valueToLoad);
  machine.incrementIP();
}

// STORE
void StoreInstruction::execute(Ram& machine) {
  int valueToStore = machine.getDataMemory().getAccumulator();
  int targetAddress = operand_.getValue();
  AddressingMode mode = operand_.getMode();
  if (mode == AddressingMode::DIRECT) {
    machine.getDataMemory().write(targetAddress, valueToStore);
  } else if (mode == AddressingMode::INDIRECT) {
    int effectiveAddress = machine.getDataMemory().read(targetAddress);
    machine.getDataMemory().write(effectiveAddress, valueToStore);
  } else {
    throw std::runtime_error("Direccionamiento inmediato no permitido en STORE");
  }
  machine.incrementIP();
}

// ARITMÉTICAS
void AddInstruction::execute(Ram& machine) {
  int result = machine.getALU().add(machine.getDataMemory().getAccumulator(), resolveValue(machine));
  machine.getDataMemory().setAccumulator(result);
  machine.incrementIP();
}

void SubInstruction::execute(Ram& machine) {
  int result = machine.getALU().sub(machine.getDataMemory().getAccumulator(), resolveValue(machine));
  machine.getDataMemory().setAccumulator(result);
  machine.incrementIP();
}

void MulInstruction::execute(Ram& machine) {
  int result = machine.getALU().mul(machine.getDataMemory().getAccumulator(), resolveValue(machine));
  machine.getDataMemory().setAccumulator(result);
  machine.incrementIP();
}

void DivInstruction::execute(Ram& machine) {
  int result = machine.getALU().div(machine.getDataMemory().getAccumulator(), resolveValue(machine));
  machine.getDataMemory().setAccumulator(result);
  machine.incrementIP();
}

// E/S
void ReadInstruction::execute(Ram& machine) {
  int targetAddress = operand_.getValue();
  if (operand_.getMode() == AddressingMode::DIRECT && targetAddress == 0) {
    throw std::runtime_error("READ 0 es una instrucción ilegal (no se puede leer en el acumulador)");
  }
  if (operand_.getMode() == AddressingMode::IMMEDIATE) {
    throw std::runtime_error("Direccionamiento inmediato no permitido en READ");
  }
  int valueFromTape = machine.getFromInput();
  if (operand_.getMode() == AddressingMode::DIRECT) {
    machine.getDataMemory().write(targetAddress, valueFromTape);
  } else if (operand_.getMode() == AddressingMode::INDIRECT) {
    int effectiveAddress = machine.getDataMemory().read(targetAddress);
    machine.getDataMemory().write(effectiveAddress, valueFromTape);
  } else {
    throw std::runtime_error("Direccionamiento inmediato no permitido en READ");
  }
  machine.incrementIP();
}

void WriteInstruction::execute(Ram& machine) {
  if (operand_.getMode() == AddressingMode::DIRECT && operand_.getValue() == 0) {
    throw std::runtime_error("WRITE 0 es una instrucción ilegal (no se puede escribir el acumulador)");
  }
  machine.sendToOutput(resolveValue(machine));
  machine.incrementIP();
}

// SALTOS
void JumpInstruction::execute(Ram& machine) {
  machine.setIP(operand_.getValue());
}

void JZeroInstruction::execute(Ram& machine) {
  if (machine.getALU().jzero(machine.getDataMemory().getAccumulator())) {
    machine.setIP(operand_.getValue());
  } else {
    machine.incrementIP();
  }
}

void JGtzInstruction::execute(Ram& machine) {
  if (machine.getALU().jgtz(machine.getDataMemory().getAccumulator())) {
    machine.setIP(operand_.getValue());
  } else {
    machine.incrementIP();
  }
}


// HALT
void HaltInstruction::execute(Ram& machine) {
  machine.halt();
}
