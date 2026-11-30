/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 *
 * @author Adrián Castro Rodríguez
 *         Román Gómez Delgado
 * @since Feb 24 2026
 * @desc Implementación de las Unidades de Cinta.
 *       Gestiona el flujo de datos de entrada mediante un cabezal de
 *       lectura secuencial y el almacenamiento de resultados en la
 *       cinta de salida.
 */

#include <fstream>
#include <sstream>
#include <iostream>
#include <stdexcept>

#include "../include/tape.h"

const std::vector<int>& Tape::getData() const {
  return data_;
}

InputUnit::InputUnit(const std::string& filename) : head_(0) {
  std::ifstream file(filename);
  if (!file.is_open()) throw std::runtime_error("No se pudo abrir el fichero: " + filename);
  std::vector<int> input_data;
  std::string token;
  while (file >> token) {
    size_t used = 0;
    int number = 0;
    try {
      number = std::stoi(token, &used);
    } catch (const std::exception&) {
      used = 0;
    }
    if (used != token.size()) {
      throw std::runtime_error("Valor no válido en la cinta de entrada: " + token);
    }
    input_data.push_back(number);
  }
  data_ = input_data;
}

int InputUnit::read() {
  if (head_ >= data_.size()) {
    throw std::runtime_error("Fin de la cinta de entrada");
  }
  return data_[head_++];
}

bool InputUnit::hasMoreData() const {
  return head_ < data_.size();
}

void OutputUnit::printTape(const std::string& filename) {
  std::ofstream file(filename);
  if (!file.is_open()) throw std::runtime_error("No se pudo abrir el fichero: " + filename);
  if (data_.empty()) file << "(vacía)";
  else for (int val : data_) file << val << ' ';
  std::cout << std::endl;
}

void OutputUnit::write(int value) {
  data_.push_back(value);
}

void OutputUnit::clear() {
  data_.clear();
}
