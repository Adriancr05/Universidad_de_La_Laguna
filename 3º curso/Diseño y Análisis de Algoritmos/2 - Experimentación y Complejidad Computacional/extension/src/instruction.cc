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

#include <stdexcept>

#include "../include/ram.h"
#include "../include/instruction.h"

/**
 * @brief Registro al que se refiere el operando: i (directo) o el contenido de Ri (*i).
 */
int Instruction::resolveRegister(Ram& machine) const {
  if (operand_.getMode() == AddressingMode::INDIRECT) {
    return machine.getDataMemory().read(operand_.getValue());
  }
  return operand_.getValue();
}

/**
 * @brief Posición del vector indicada por el operando: j en i[j], el contenido
 *        de Rj en i[*j], o -1 si el operando no lleva posición.
 */
int Instruction::resolveIndex(Ram& machine) const {
  if (!operand_.hasIndex()) return -1;
  if (!operand_.isIndexIndirect()) return operand_.getIndex();
  return machine.getDataMemory().read(operand_.getIndex());
}

int Instruction::resolveValue(Ram& machine) const {
  if (operand_.getMode() == AddressingMode::IMMEDIATE) {
    return operand_.getValue();
  }
  return machine.getDataMemory().read(resolveRegister(machine), resolveIndex(machine));
}

// LOAD
void LoadInstruction::execute(Ram& machine) {
  int valueToLoad = resolveValue(machine);
  machine.getDataMemory().setAccumulator(valueToLoad);
  machine.incrementIP();
}

// STORE
void StoreInstruction::execute(Ram& machine) {
  if (operand_.getMode() == AddressingMode::IMMEDIATE) {
    throw std::runtime_error("Direccionamiento inmediato no permitido en STORE");
  }
  int valueToStore = machine.getDataMemory().getAccumulator();
  machine.getDataMemory().write(valueToStore, resolveRegister(machine), resolveIndex(machine));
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
  if (operand_.getMode() == AddressingMode::IMMEDIATE) {
    throw std::runtime_error("Direccionamiento inmediato no permitido en READ");
  }
  if (operand_.getMode() == AddressingMode::DIRECT && operand_.getValue() == 0 && !operand_.hasIndex()) {
    throw std::runtime_error("READ 0 es una instrucción ilegal (no se puede leer en el acumulador)");
  }
  int targetRegister = resolveRegister(machine);
  if (targetRegister == 0) {
    throw std::runtime_error("No se puede leer en el acumulador R0");
  }
  int position = resolveIndex(machine);
  const TapeCell cell = machine.getFromInput();
  if (cell.is_vector) {
    if (position != -1) {
      throw std::runtime_error("No se puede guardar un vector en una posición de otro vector");
    }
    machine.getDataMemory().getRegister(targetRegister);  // comprueba que el registro exista
    machine.getDataMemory().setRegister(new RegisterVector(cell.values), targetRegister);
  } else {
    machine.getDataMemory().write(cell.values[0], targetRegister, position);
  }
  machine.incrementIP();
}

void WriteInstruction::execute(Ram& machine) {
  if (operand_.getMode() == AddressingMode::IMMEDIATE) {
    machine.sendToOutput({{operand_.getValue()}, false});
    machine.incrementIP();
    return;
  }
  if (operand_.getMode() == AddressingMode::DIRECT && operand_.getValue() == 0 && !operand_.hasIndex()) {
    throw std::runtime_error("WRITE 0 es una instrucción ilegal (no se puede escribir el acumulador)");
  }
  int sourceRegister = resolveRegister(machine);
  if (sourceRegister == 0) {
    throw std::runtime_error("No se puede escribir el acumulador R0");
  }
  int position = resolveIndex(machine);
  auto* vecReg = dynamic_cast<RegisterVector*>(machine.getDataMemory().getRegister(sourceRegister));
  if (vecReg != nullptr && position == -1) {
    machine.sendToOutput({vecReg->getVector(), true});  // el vector completo
  } else {
    machine.sendToOutput({{machine.getDataMemory().read(sourceRegister, position)}, false});
  }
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
