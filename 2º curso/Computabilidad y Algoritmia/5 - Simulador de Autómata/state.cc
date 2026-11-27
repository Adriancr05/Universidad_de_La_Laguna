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
 * Archivo state.cc: programa de implementación de la clase State.
 * Contiene la implementación de la clase State.
 */

#include "state.h"

/**
 * @brief Constructor por defecto de la clase State.
 */
State::State() : label_(0), is_final_(false), transitions_() {}


/**
 * @brief Constructor que inicializa el estado con una etiqueta, un indicador de aceptación y sus transiciones.
 * @param label Identificador del estado.
 * @param is_final Indica si el estado es un estado de aceptación (true) o no (false).
 * @param transitions Mapa de transiciones donde la clave es el símbolo de entrada y el valor es el estado destino.
 */
State::State(const int label, bool is_final, const std::multimap<char, int>& transitions) :
  label_(label),
  is_final_(is_final),
  transitions_(transitions)
  {}

/**
 * @brief Obtiene la etiqueta (número identificador) del estado.
 * @return La etiqueta del estado.
 */
int State::get_label() const {
  return label_;
}

/**
 * @brief Indica si el estado es un estado de aceptación.
 * @return true si el estado es de aceptación, false en caso contrario.
 */
bool State::get_is_final() const {
  return is_final_;
}

/**
 * @brief Devuelve el mapa de transiciones asociadas al estado.
 * @return Referencia constante al multimap que contiene las transiciones del estado.
 */
const std::multimap<char, int>& State::get_transitions() const {
  return transitions_;
}

/**
 * @brief Sobrecarga del operador de entrada para leer un estado desde un flujo de entrada.
 * @param is Flujo de entrada (input stream).
 * @param state Referencia al objeto State que se rellenará con los datos leídos.
 * @return Referencia al flujo de entrada modificado.
 */
std::istream& operator>>(std::istream& is, State& state) {
  int label;
  bool is_final;
  std::multimap<char, int> transitions;
  char symbol;
  int next_state;
  int number_of_transitions;
  is >> label >> is_final >> number_of_transitions;
  if (is_final != 0 && is_final != 1) {
    std::cerr << "Identificador del estado de aceptación incorrecto." << std::endl;
    exit(1);
  }
  for (int i = 0; i < number_of_transitions; i++) {
    is >> symbol >> next_state;
    transitions.insert({symbol, next_state});
  }
  state = State(label, is_final, transitions);
  return is;
}
