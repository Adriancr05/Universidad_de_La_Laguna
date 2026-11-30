/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 *
 * @author Adrián Castro Rodríguez
 *         Román Gómez Delgado
 * @since Feb 24 2026
 * @desc Jerarquía de clases para las instrucciones de la Máquina RAM.
 *       Define la clase base abstracta Instruction y sus derivadas para
 *       operaciones de transferencia, aritmética, E/S y control de flujo.
 */

#ifndef INSTRUCTION_H
#define INSTRUCTION_H

#include <iostream>
#include <string>

#include "operand.h"

class Ram;

class Instruction {
 public:
  Instruction(Operand op, int lc) : operand_(op), lineCounter_(lc) {}
  virtual ~Instruction() {}
  virtual void execute(Ram&) = 0;
  int resolveValue(Ram&) const;
  int resolveRegister(Ram&) const;
  int resolveIndex(Ram&) const;
  int getLine() const { return lineCounter_; }
  const std::string& getText() const { return text_; }
  void setText(const std::string& text) { text_ = text; }
 protected:
  Operand operand_;
  int lineCounter_;
  std::string text_;  // Texto de la instrucción en el programa, para los mensajes de error
};

class LoadInstruction : public Instruction {
 public:
  LoadInstruction(Operand op, int lc) : Instruction(op, lc) {}
  void execute(Ram&) override;
};

class StoreInstruction : public Instruction {
 public:
  StoreInstruction(Operand op, int lc) : Instruction(op, lc) {}
  void execute(Ram&) override;
};


class AddInstruction : public Instruction {
 public:
  AddInstruction(Operand op, int lc) : Instruction(op, lc) {}
  void execute(Ram&) override;
};

class SubInstruction : public Instruction {
 public:
  SubInstruction(Operand op, int lc) : Instruction(op, lc) {}
  void execute(Ram&) override;
};

class MulInstruction : public Instruction {
 public:
  MulInstruction(Operand op, int lc) : Instruction(op, lc) {}
  void execute(Ram&) override;
};

class DivInstruction : public Instruction {
 public:
  DivInstruction(Operand op, int lc) : Instruction(op, lc) {}
  void execute(Ram&) override;
};

class ReadInstruction : public Instruction {
 public:
  ReadInstruction(Operand op, int lc) : Instruction(op, lc) {}
  void execute(Ram&) override;
};

class WriteInstruction : public Instruction {
 public:
  WriteInstruction(Operand op, int lc) : Instruction(op, lc) {}
  void execute(Ram&) override;
};

class JumpInstruction : public Instruction {
 public:
  JumpInstruction(Operand op, int lc) : Instruction(op, lc) {}
  void execute(Ram&) override;
};

class JZeroInstruction : public Instruction {
 public:
  JZeroInstruction(Operand op, int lc) : Instruction(op, lc) {}
  void execute(Ram&) override;
};

class JGtzInstruction : public Instruction {
 public:
  JGtzInstruction(Operand op, int lc) : Instruction(op, lc) {}
  void execute(Ram&) override;
};

class HaltInstruction : public Instruction {
 public:
  explicit HaltInstruction(int lc = 0) : Instruction(Operand(0, AddressingMode::IMMEDIATE), lc) {}
  void execute(Ram&) override;
};

#endif  // INSTRUCTION_H
