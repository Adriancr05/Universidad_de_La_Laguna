/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Asignatura: Computabilidad y Algoritmia
 * Curso: 2º
 * Práctica 8: Gramáticas en Forma Normal de Chomsky
 * Autor: Adrián Castro Rodríguez
 * Correo: alu0101649931@ull.edu.es
 * Fecha: 5/11/2024
 * Archivo grammar.h: programa de implementación de la clase Grammar.
 * Contiene la implementación de la clase Grammar.
 */

#include "grammar.h"

/**
 * @brief Constructor por defecto de la clase Grammar.
 */
Grammar::Grammar() : terminals_(), non_terminals_(), productions_() {}

/**
 * @brief Constructor de la clase Grammar con parámetros.
 * @param terminals Conjunto de símbolos terminales.
 * @param non_terminals Conjunto de símbolos no terminales.
 * @param productions Multimap de producciones donde la clave es un no terminal y el valor es la producción correspondiente.
 */
Grammar::Grammar(const std::set<char>& terminals,
                 const std::set<char>& non_terminals,
                 const std::multimap<char, std::string>& productions) {
  for (const char terminal : terminals) {
    if (terminal < 'a' || terminal > 'z') {
      std::cerr << "Los símbolos terminales deben ser una letra minúscula del alfabeto latino" << std::endl;
      exit(1);
    }
  }
  for (const char non_terminal : non_terminals) {
    if (non_terminal < 'A' || non_terminal > 'Z') {
      std::cerr << "Los símbolos no terminales deben ser una letra mayúscula del alfabeto latino" << std::endl;
      exit(1);
    }
  }
  for (const auto& production : productions) {
    if (non_terminals.find(production.first) == non_terminals.end()) {
      std::cerr << "El no terminal " << production.first << " no pertenece al conjunto de no terminales" << std::endl;
      exit(1);
    }
    if (production.second.length() == 1) {
      if (production.second == "&") {
        std::cerr << "La gramática contiene producciones vacías" << std::endl;
        exit(1);
      }
      if (terminals.find(production.second[0]) == terminals.end() && non_terminals.find(production.second[0]) != non_terminals.end()) {
        std::cerr << "La gramática contiene producciones unitarias" << std::endl;
        exit(1);
      }
    }
    for (const char symbol : production.second) {
      if (terminals.find(symbol) == terminals.end() && non_terminals.find(symbol) == non_terminals.end()) {
        std::cerr << "El símbolo " << symbol << " no pertenece al conjunto de terminales y no terminales" << std::endl;
        exit(1);
      }
    }
  }
  terminals_ = terminals;
  non_terminals_ = non_terminals;
  productions_ = productions;
}

/**
 * @brief Obtiene el conjunto de símbolos terminales.
 * @return Un conjunto de caracteres que representan los símbolos terminales.
 */
const std::set<char>& Grammar::get_terminals() const {
  return terminals_;
}

/**
 * @brief Obtiene el conjunto de símbolos no terminales.
 * @return Un conjunto de caracteres que representan los símbolos no terminales.
 */
const std::set<char>& Grammar::get_non_terminals() const {
  return non_terminals_;
}

/**
 * @brief Obtiene el conjunto de producciones de la gramática.
 * @return Un multimap que asocia no terminales a sus producciones correspondientes.
 */
const std::multimap<char, std::string>& Grammar::get_productions() const {
  return productions_;
}

/**
 * @brief Método que transforma la gramática a forma normal de Chomsky (CNF).
 */
void Grammar::CNF() {
  std::map<char, char> new_terminal_productions;
  for (auto& production : productions_) {
    if (production.second.length() >= 2) {
      std::string new_production = "";
      for (const char symbol : production.second) {
        if (terminals_.find(symbol) != terminals_.end()) {
          if (new_terminal_productions.find(symbol) == new_terminal_productions.end()) {
            char new_left = NewNonTerminal();
            new_terminal_productions.insert({symbol, new_left});
            non_terminals_.insert(new_left);
            productions_.insert({new_left, std::string(1, symbol)});
            new_production += new_left;
          } else {
            new_production += new_terminal_productions.find(symbol)->second;
          }
        } else {
          new_production += symbol;
        }
      }
      production.second = new_production;
    }
  }
  std::map<std::string, char> new_non_terminal_productions;
  bool changes = true;
  while (changes) {
    changes = false;
    for (auto& production : productions_) {
      if (production.second.length() >= 3) {
        changes = true;
        char new_non_terminal = NewNonTerminal();
        new_non_terminal_productions.insert({production.second, new_non_terminal});
        non_terminals_.insert(new_non_terminal);
        productions_.insert({new_non_terminal, production.second.substr(1)});
        production.second = std::string(1, production.second[0]) + std::string(1, new_non_terminal);
      }
    }
  }
}

/**
 * @brief Genera un nuevo símbolo no terminal que no esté en uso y sale del programa si están todos en uso
 * @return Un carácter que representa un nuevo no terminal.
 */
const char Grammar::NewNonTerminal() const {
  for (char i = 'A'; i <= 'Z'; i++) {
    if (non_terminals_.find(i) == non_terminals_.end()) {
      return i;
    }
  }
  std::cerr << "No hay símbolos no terminales disponibles en el rango A-Z" << std::endl;
  exit(1);
}

/**
 * @brief Sobrecarga del operador de extracción para leer la gramática desde un flujo de entrada.
 * @param is Flujo de entrada desde el que se lee la gramática.
 * @param grammar Objeto de la gramática donde se almacenan los datos leídos.
 * @return Referencia al flujo de entrada modificado.
 */
std::istream& operator>>(std::istream& is, Grammar& grammar) {
  int number_terminals, number_non_terminals, number_productions;
  std::set<char> terminals, non_terminals;
  std::multimap<char, std::string> productions;
  is >> number_terminals;
  for (int i = 0; i < number_terminals; i++) {
    char terminal;
    is >> terminal;
    terminals.insert(terminal);
  }
  is >> number_non_terminals;
  for (int i = 0; i < number_non_terminals; i++) {
    char non_terminal;
    is >> non_terminal;
    non_terminals.insert(non_terminal);
  }
  is >> number_productions;
  for (int i = 0; i < number_productions; i++) {
    char left_production;
    std::string right_production;
    is >> left_production >> right_production;
    productions.insert({left_production, right_production});
  }
  grammar = Grammar(terminals, non_terminals, productions);
  return is;
}

/**
 * @brief Sobrecarga del operador de inserción para escribir la gramática en un flujo de salida.
 * @param os Flujo de salida donde se escribe la gramática.
 * @param grammar Objeto de la gramática que se va a escribir.
 * @return Referencia al flujo de salida modificado.
 */
std::ostream& operator<<(std::ostream& os, const Grammar& grammar) {
  os << grammar.get_terminals().size() << std::endl;
  for (const char terminal : grammar.get_terminals()) {
    os << terminal << std::endl;
  }
  os << grammar.get_non_terminals().size() << std::endl;
  for (const char non_terminal : grammar.get_non_terminals()) {
    os << non_terminal << std::endl;
  }
  os << grammar.get_productions().size() << std::endl;
  for (const auto& production : grammar.get_productions()) {
    if (production.first == 'S') {
      os << production.first << " → " << production.second << std::endl;
    }
  }
  for (const auto& production : grammar.get_productions()) {
    if (production.first != 'S') {
      os << production.first << " → " << production.second << std::endl;
    }
  }
  return os;
}
