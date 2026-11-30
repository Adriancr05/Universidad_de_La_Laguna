/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 *
 * @author Adrián Castro Rodríguez
 *         Román Gómez Delgado
 * @since Feb 24 2026
 * @desc Analizador sintáctico (Parser) del lenguaje RAM.
 *       Se encarga de leer el fichero de entrada, gestionar etiquetas,
 *       limpiar el código de comentarios y transformar los mnemónicos
 *       en objetos de la jerarquía Instruction.
 */

#ifndef PARSER_H
#define PARSER_H

#include <map>
#include <string>
#include <vector>

#include "operand.h"
#include "ram.h"

class Parser {
 public:
  std::vector<Instruction*> parse(const std::string&);
 private:
  std::map<std::string, int> label_table_;
  std::string cleanLine(std::string);
  Instruction* createInstruction(std::string, std::string, int);
};

#endif  // PARSER_H
