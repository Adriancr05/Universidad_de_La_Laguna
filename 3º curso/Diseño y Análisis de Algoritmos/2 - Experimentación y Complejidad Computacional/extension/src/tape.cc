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

#include <cctype>
#include <fstream>
#include <sstream>
#include <iostream>
#include <stdexcept>

#include "../include/tape.h"

const std::vector<TapeCell>& Tape::getData() const {
  return data_;
}

namespace {

/**
 * @brief Convierte a entero un valor de la cinta, comprobando que sea un número.
 */
int toNumber(const std::string& text) {
  size_t used = 0;
  int value = 0;
  try {
    value = std::stoi(text, &used);
  } catch (const std::exception&) {
    used = 0;
  }
  if (text.empty() || used != text.size()) {
    throw std::runtime_error("Valor no válido en la cinta de entrada: " + text);
  }
  return value;
}

std::string trim(const std::string& text) {
  size_t first = text.find_first_not_of(" \t\r\n");
  if (first == std::string::npos) return "";
  size_t last = text.find_last_not_of(" \t\r\n");
  return text.substr(first, last - first + 1);
}

}  // namespace

InputUnit::InputUnit(const std::string& filename) : head_(0) {
  std::ifstream file(filename);
  if (!file.is_open()) {
    throw std::runtime_error("No se pudo abrir el fichero: " + filename);
  }
  // Se lee el fichero completo: números separados por espacios y vectores [x,y,z]
  std::stringstream buffer;
  buffer << file.rdbuf();
  const std::string content = buffer.str();
  size_t pos = 0;
  while (pos < content.size()) {
    if (isspace(static_cast<unsigned char>(content[pos]))) {
      ++pos;
      continue;
    }
    TapeCell cell;
    if (content[pos] == '[') {
      size_t end = content.find(']', pos);
      if (end == std::string::npos) {
        throw std::runtime_error("Formato de vector incorrecto (falta ']'): [x,y,z]");
      }
      cell.is_vector = true;
      std::stringstream items(content.substr(pos + 1, end - pos - 1));
      std::string item;
      while (std::getline(items, item, ',')) {
        item = trim(item);
        if (!item.empty()) cell.values.push_back(toNumber(item));
      }
      pos = end + 1;
    } else {
      size_t end = pos;
      while (end < content.size() && !isspace(static_cast<unsigned char>(content[end])) &&
             content[end] != '[') {
        ++end;
      }
      cell.values.push_back(toNumber(content.substr(pos, end - pos)));
      pos = end;
    }
    data_.push_back(cell);
  }
}

const TapeCell& InputUnit::read() {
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
  if (!file.is_open()) {
    throw std::runtime_error("No se pudo abrir el fichero: " + filename);
  }
  if (data_.empty()) file << "(vacía)";
  for (const TapeCell& cell : data_) {
    if (!cell.is_vector) {
      file << cell.values[0] << ' ';
      continue;
    }
    file << '[';
    for (size_t i = 0; i < cell.values.size(); i++) {
      file << cell.values[i] << (i + 1 < cell.values.size() ? "," : "");
    }
    file << "] ";
  }
  file << std::endl;
}

void OutputUnit::write(const TapeCell& value) {
  data_.push_back(value);
}

void OutputUnit::clear() {
  data_.clear();
}
