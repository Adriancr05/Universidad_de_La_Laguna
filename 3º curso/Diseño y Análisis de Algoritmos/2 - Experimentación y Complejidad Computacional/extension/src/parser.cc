/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 *
 * @author Adrián Castro Rodríguez
 *         Román Gómez Delgado
 * @since Feb 24 2026
 * @desc Implementación del Parser para la Máquina RAM.
 *       Procesa el archivo de texto fuente, gestiona la tabla de etiquetas
 *       y traduce mnemónicos y operandos a objetos Instruction.
 */

#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <set>
#include <stdexcept>

#include "../include/parser.h"

std::string Parser::cleanLine(std::string line) {
  size_t comment_pos = line.find('#');
  if (comment_pos != std::string::npos) line = line.substr(0, comment_pos);
  line.erase(0, line.find_first_not_of(" \t\r\n"));
  size_t last = line.find_last_not_of(" \t\r\n");
  if (std::string::npos != last) {
    line.erase(last + 1);
  }
  return line;
}

namespace {

const std::set<std::string> kMnemonics = {
  "LOAD", "STORE", "ADD", "SUB", "MUL", "DIV", "READ", "WRITE",
  "JUMP", "JZERO", "JGTZ", "HALT"
};

/**
 * @brief Convierte a entero el número de un operando, comprobando que todo
 *        el texto sea un número (rechaza, por ejemplo, "=abc" o "3x").
 */
int toNumber(const std::string& text, const std::string& operand) {
  size_t used = 0;
  int value = 0;
  try {
    value = std::stoi(text, &used);
  } catch (const std::exception&) {
    used = 0;
  }
  if (text.empty() || used != text.size()) {
    throw std::runtime_error("Operando no válido: " + operand);
  }
  return value;
}

bool isJump(const std::string& mnemonic) {
  return mnemonic == "JUMP" || mnemonic == "JZERO" || mnemonic == "JGTZ";
}

}  // namespace

std::vector<Instruction*> Parser::parse(const std::string& filename) {
  std::ifstream file(filename);
  if (!file.is_open()) throw std::runtime_error("No se pudo abrir el fichero: " + filename);
  // Texto de cada instrucción (sin comentarios ni etiqueta) y su línea en el fichero
  std::vector<std::pair<std::string, int>> instructions_text;
  std::string raw_line;
  label_table_.clear();
  int instruction_count = 0;
  int lineCounter = 0;
  while (std::getline(file, raw_line)) {
    lineCounter++;
    std::string line = cleanLine(raw_line);
    if (line.empty()) continue;
    size_t colon_pos = line.find(':');
    if (colon_pos != std::string::npos) {
      std::string label = cleanLine(line.substr(0, colon_pos));
      if (label.empty() || label_table_.count(label)) {
        throw std::runtime_error("Línea " + std::to_string(lineCounter) + " (" + line + "). Error: " +
          (label.empty() ? std::string("Etiqueta vacía") : "Etiqueta repetida: " + label));
      }
      label_table_[label] = instruction_count;
      line = cleanLine(line.substr(colon_pos + 1));
    }
    if (!line.empty()) {
      instructions_text.push_back({line, lineCounter});
      instruction_count++;
    }
  }
  std::vector<Instruction*> program;
  for (const auto& [text, line] : instructions_text) {
    std::stringstream ss(text);
    std::string mnemonic, op_str, extra;
    ss >> mnemonic >> op_str >> extra;
    try {
      if (!extra.empty()) throw std::runtime_error("Sobra texto en la instrucción: " + extra);
      Instruction* instruction = createInstruction(mnemonic, op_str, line);
      instruction->setText(text);
      program.push_back(instruction);
    } catch (const std::exception& e) {
      for (Instruction* created : program) delete created;
      throw std::runtime_error("Línea " + std::to_string(line) + " (" + text + "). Error: " + e.what());
    }
  }
  return program;
}

Instruction* Parser::createInstruction(std::string mnemonic, std::string op_str, int lc) {
  std::transform(mnemonic.begin(), mnemonic.end(), mnemonic.begin(), ::toupper);
  if (!kMnemonics.count(mnemonic)) {
    throw std::runtime_error("Instrucción desconocida: " + mnemonic);
  }
  if (mnemonic == "HALT") {
    if (!op_str.empty()) throw std::runtime_error("HALT no lleva operando");
    return new HaltInstruction(lc);
  }
  if (op_str.empty()) {
    throw std::runtime_error(mnemonic + " necesita un operando");
  }
  Operand op;
  if (isJump(mnemonic)) {
    // Los saltos llevan una etiqueta (o, como en la figura del enunciado, =n)
    if (label_table_.count(op_str)) {
      op = Operand(label_table_[op_str], AddressingMode::IMMEDIATE);
    } else if (op_str[0] == '=') {
      op = Operand(toNumber(op_str.substr(1), op_str), AddressingMode::IMMEDIATE);
    } else {
      throw std::runtime_error("Etiqueta no encontrada: " + op_str);
    }
  } else if (op_str[0] == '=') {
    op = Operand(toNumber(op_str.substr(1), op_str), AddressingMode::IMMEDIATE);
  } else {
    // i, *i y, con la extensión, i[j] (posición j) o i[*j] (posición guardada en Rj)
    std::string reg = op_str;
    AddressingMode mode = AddressingMode::DIRECT;
    if (reg[0] == '*') {
      mode = AddressingMode::INDIRECT;
      reg = reg.substr(1);
    }
    size_t bracket = reg.find('[');
    if (bracket == std::string::npos) {
      op = Operand(toNumber(reg, op_str), mode);
    } else {
      if (reg.back() != ']') {
        throw std::runtime_error("Formato de operando de vector incorrecto (i[j] o i[*j]): " + op_str);
      }
      std::string index = reg.substr(bracket + 1, reg.size() - bracket - 2);
      bool indexIndirect = !index.empty() && index[0] == '*';
      if (indexIndirect) index = index.substr(1);
      op = Operand(toNumber(reg.substr(0, bracket), op_str), mode);
      op.setIndex(toNumber(index, op_str), indexIndirect);
    }
  }
  if (mnemonic == "LOAD")  return new LoadInstruction(op, lc);
  if (mnemonic == "STORE") return new StoreInstruction(op, lc);
  if (mnemonic == "ADD")   return new AddInstruction(op, lc);
  if (mnemonic == "SUB")   return new SubInstruction(op, lc);
  if (mnemonic == "MUL")   return new MulInstruction(op, lc);
  if (mnemonic == "DIV")   return new DivInstruction(op, lc);
  if (mnemonic == "READ")  return new ReadInstruction(op, lc);
  if (mnemonic == "WRITE") return new WriteInstruction(op, lc);
  if (mnemonic == "JUMP")  return new JumpInstruction(op, lc);
  if (mnemonic == "JZERO") return new JZeroInstruction(op, lc);
  return new JGtzInstruction(op, lc);
}
