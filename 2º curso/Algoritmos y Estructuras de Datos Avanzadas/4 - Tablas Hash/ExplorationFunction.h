#pragma once

#include "DispersionFunction.h"

template <class Key>
class ExplorationFunction {
 public:
  virtual unsigned operator()(const Key&, unsigned) const = 0;
};

template <class Key>
class LinearExploration : public ExplorationFunction<Key> {
 public:
  unsigned operator()(const Key& k, unsigned i) const override {
    return i;
  }
};

template <class Key>
class QuadraticExploration : public ExplorationFunction<Key> {
 public:
  unsigned operator()(const Key& k, unsigned i) const override {
    return i * i;
  }
};

template <class Key>
class DoubleHashing : public ExplorationFunction<Key> {
 public:
  explicit DoubleHashing(const DispersionFunction<Key>& fd) : fd_(fd) {}

  unsigned operator()(const Key& k, unsigned i) const override {
    return fd_(k) * i;
  }

 private:
  const DispersionFunction<Key>& fd_;
};

template <class Key>
class Rehashing : public ExplorationFunction<Key> {
 public:
  unsigned operator()(const Key& k, unsigned i) const override {
    srand(static_cast<long>(k));
    unsigned d = 0;
    for (int j = 0; j < i; j++) {
      d = rand();
    }
    return d;
  }
};
