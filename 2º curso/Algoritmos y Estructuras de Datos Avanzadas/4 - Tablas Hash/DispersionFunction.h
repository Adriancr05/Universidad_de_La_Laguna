#pragma once

#include <cstdlib>
#include <stdexcept>

template <class Key>
class DispersionFunction {
 public:
  virtual unsigned operator()(const Key&) const = 0;
};

template <class Key>
class Module : public DispersionFunction<Key> {
 public:
  explicit Module(const unsigned tableSize) : tableSize_(tableSize) {
    if (tableSize_ == 0) throw std::invalid_argument("El tamaño de tabla no puede ser 0");
  }

  unsigned operator()(const Key& k) const override {
    return static_cast<long>(k) % tableSize_;
  }

 private:
  unsigned tableSize_;
};

template <class Key>
class SumBased : public DispersionFunction<Key> {
 public:
  explicit SumBased(const unsigned tableSize) : tableSize_(tableSize) {
    if (tableSize_ == 0) throw std::invalid_argument("El tamaño de tabla no puede ser 0");
  }

  unsigned operator()(const Key& k) const override {
    unsigned d = 0, x = static_cast<long>(k);
    while (x > 0) {
      d += x % 10;
      x /= 10;
    }
    return d % tableSize_;
  }

 private:
  unsigned tableSize_;
};

template <class Key>
class Pseudorandom : public DispersionFunction<Key> {
 public:
  explicit Pseudorandom(const unsigned tableSize) : tableSize_(tableSize) {
    if (tableSize_ == 0) throw std::invalid_argument("El tamaño de tabla no puede ser 0");
  }

  unsigned operator()(const Key& k) const override {
    srand(static_cast<long>(k));
    return rand() % tableSize_;
  }

 private:
  unsigned tableSize_;
};
