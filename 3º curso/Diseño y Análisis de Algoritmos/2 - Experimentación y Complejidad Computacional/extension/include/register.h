/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Diseño y Análisis de Algoritmos
 *
 * @author Adrián Castro Rodríguez
 *         Román Gómez Delgado
 * @since Feb 24 2026
 * @desc Representación de un registro individual de la Máquina RAM.
 *       Define la unidad mínima de almacenamiento de datos, permitiendo
 *       operaciones de acceso, modificación y reinicio del valor contenido.
 */

#ifndef REGISTER_H
#define REGISTER_H

#include <vector>

class Register {
public:
  virtual ~Register() {};
  virtual void reset() = 0;
  virtual int getValue(size_t = 0) const = 0;
  virtual void setValue(int, size_t = 0) = 0;
};

class RegisterInt : public Register {
 public:
  RegisterInt() : value_(0) {}
  void reset() override { value_ = 0; }
  int getValue(size_t /* index */ = 0) const override { return value_; }
  void setValue(int val, size_t /* index */ = 0) override { value_ = val; }
 private:
  int value_;
};

class RegisterVector : public Register {
 public:
  RegisterVector() : value_() {}
  explicit RegisterVector(std::vector<int> val) : value_(val) {}
  void reset() override { value_ = {}; }
  int getValue(size_t index = 0) const override { return value_[index]; }
  void setValue(int val, size_t index = 0) override { value_[index] = val; }
  const std::vector<int> getVector() { return value_; }
  void resize(size_t newSize, int defaultValue = 0) { value_.resize(newSize, defaultValue); }
  size_t size() const { return value_.size(); }
 private:
  std::vector<int> value_;
};

#endif  // REGISTER_H
