/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Asignatura: Computabilidad y Algoritmia
 * Curso: 2º
 * Práctica 6: Diseño e implementación de un simulador de autómatas finitos
 * Autor: Adrián Castro Rodríguez
 * Correo: alu0101649931@ull.edu.es
 * Fecha: 22/10/2024
 * Archivo automaton.cc: programa de implementación de la clase Automaton.
 * Contiene la implementación de la clase Automaton.
 */

#include "automaton.h"

/**
 * @brief Constructor por defecto.
 */
Automaton::Automaton() : initial_state_(0), alphabet_(), final_states_(), states_() {}

/**
 * @brief Constructor que inicializa el autómata a partir de una descripción en formato string.
 * @param input String que contiene la descripción del autómata.
 */
Automaton::Automaton(const std::string& input) {
  std::istringstream fa(input);
  std::string line;
  int number_of_states;
  std::getline(fa, line);
  std::istringstream alphabet_line(line);
  alphabet_line >> alphabet_;
  std::getline(fa, line);
  for (const char character : line) {
    if (character == ' ') {
      std::cerr << "Número de estados incorrecto." << std::endl;
      exit(1);
    }
  }
  number_of_states = std::stoi(line);
  std::getline(fa, line);
  for (const char character : line) {
    if (character == ' ') {
      std::cerr << "Estado de arranque incorrecto." << std::endl;
      exit(1);
    }
  }
  initial_state_ = std::stoi(line);
  if (initial_state_ < 0 || initial_state_ >= number_of_states) {
    std::cerr << "Estado de arranque incorrecto." << std::endl;
    exit(1);
  }
  int state_label = -1;
  for (int i = 0; i < number_of_states; i++) {
    std::getline(fa, line);
    std::istringstream state_line(line);
    State state;
    state_line >> state;
    if (state_label != state.get_label() - 1) {
      std::cerr << "Estados desordenados o con etiquetas repetidas." << std::endl;
      exit(1);
    }
    state_label = state.get_label();
    states_.push_back(state);
    std::istringstream state_line_2(line);
    char symbol;
    int transition, ignore;
    state_line_2 >> ignore >> ignore >> ignore;
    while (state_line_2 >> symbol >> transition) {
      if (!BelongingToAlphabet(symbol)) {
        std::cerr << "El símbolo " << symbol << " no pertence al alfabeto." << std::endl;
        exit(1);
      }
      if (transition < 0 || transition >= number_of_states) {
        std::cerr << "El estado " << transition << " no existe." << std::endl;
        exit(1);
      }
    }
    if (state.get_is_final()) {
      final_states_.insert(state.get_label());
    }
  }
}

/**
 * @brief Comprueba si una cadena de entrada es aceptada por el autómata.
 * @param stringg Cadena de entrada a verificar.
 * @return true si la cadena es aceptada, false en caso contrario.
 */
bool Automaton::CheckString(const std::string& stringg) {
  std::set<int> current_states;
  current_states.insert(initial_state_);
  current_states = EpsilonClosure(current_states);
  if (stringg == "&") {
    return IsAccepted(current_states);
  }
  for (const char symbol : stringg) {
    current_states = Transition(current_states, symbol);
    current_states = EpsilonClosure(current_states);
    if (current_states.empty()) {
      return false;
    }
  }
  return IsAccepted(current_states);
}

/**
 * @brief Verifica si un símbolo pertenece al alfabeto del autómata.
 * @param symbol El símbolo que se desea verificar.
 * @return true si el símbolo pertenece al alfabeto, false en caso contrario.
 */
bool Automaton::BelongingToAlphabet(const char symbol) const {
  return symbol == '&' || alphabet_.get_alphabet().find(symbol) != alphabet_.get_alphabet().end();
}

/**
 * @brief Comprueba si alguno de los estados actuales es un estado de aceptación.
 * @param states Conjunto de estados actuales.
 * @return true si alguno de los estados es de aceptación, false en caso contrario.
 */
bool Automaton::IsAccepted(const std::set<int>& states) const {
  for (const int label : states) {
    if (final_states_.find(label) != final_states_.end()) {
      return true;
    }
  }
  return false;
}

/**
 * @brief Calcula la clausura epsilon de un conjunto de estados.
 * @param states Conjunto de estados iniciales.
 * @return Conjunto resultante de la clausura epsilon.
 */
std::set<int> Automaton::EpsilonClosure(const std::set<int>& states) const {
  std::set<int> closure = states;
  bool added = true;
  while (added) {
    added = false;
    for (const int label : closure) {
      auto range = states_[label].get_transitions().equal_range('&');
      for (auto it = range.first; it != range.second; ++it) {
        if (closure.insert(it->second).second) {
          added = true;
        }
      }
    }
  }
  return closure;
}

/**
 * @brief Realiza una transición sobre un conjunto de estados dado un símbolo.
 * @param states Conjunto de estados iniciales.
 * @param symbol Símbolo de entrada para la transición.
 * @return Conjunto de estados alcanzables tras la transición.
 */
std::set<int> Automaton::Transition(const std::set<int>& states, const char symbol) const {
  std::set<int> new_states;
  for (const int label : states) {
    auto range = states_[label].get_transitions().equal_range(symbol);
    for (auto it = range.first; it != range.second; ++it) {
      new_states.insert(it->second);
    }
  }
  return new_states;
}
