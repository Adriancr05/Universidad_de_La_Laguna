/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 *
 * @author Adrián Castro Rodríguez
 *         Román Gómez Delgado
 * @since Feb 24 2026
 * @desc Gestión de las unidades de cinta (Entrada y Salida).
 *       Implementa el comportamiento secuencial de las cintas de la
 *       Máquina RAM para la lectura de datos y escritura de resultados.
 */

#ifndef TAPE_H
#define TAPE_H

#include <vector>
#include <string>
#include <cstddef>

/**
 * @brief Celda de una cinta: un número o un vector (de cualquier tamaño).
 */
struct TapeCell {
  std::vector<int> values;
  bool is_vector = false;
};

class Tape {
 public:
  virtual ~Tape() = default;
  const std::vector<TapeCell>& getData() const;
 protected:
  std::vector<TapeCell> data_;
};

class InputUnit : public Tape {
 public:
  InputUnit(const std::string&);
  const TapeCell& read();
  bool hasMoreData() const;
 private:
  size_t head_;
};

class OutputUnit : public Tape {
 public:
  OutputUnit() {};
  void printTape(const std::string&);
  void write(const TapeCell&);
  void clear();
};

#endif  // TAPE_H
