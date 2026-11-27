#pragma once

#include <vector>
#include <algorithm>
#include <stdexcept>

template <class Key>
class Sequence {
 public:
  virtual ~Sequence() {}
  virtual bool search(const Key& k) const = 0;
  virtual bool insert(const Key& k) = 0;
};

template <class Key>
class dynamicSequence: public Sequence<Key> {
 public:
  dynamicSequence() : block_() {}

  bool search(const Key& k) const override {
    return std::find(block_.begin(), block_.end(), k) != block_.end();
  }

  bool insert(const Key& k) override {
    block_.push_back(k);
    return true;
  }

 private:
  std::vector<Key> block_;
};

template <class Key>
class staticSequence : public Sequence<Key> {
 public:
  staticSequence(const unsigned blockSize = 1) :
    block_(blockSize), size_(0), blockSize_(blockSize)  {
    if (blockSize_ == 0) throw std::invalid_argument("El tamaño de bloque no puede ser 0");
  }

  bool search(const Key& k) const override {
    return std::find(block_.begin(), block_.end(), k) != block_.end();
  }

  bool insert(const Key& k) override {
    if (isFull()) return false;
    block_[size_++] = k;
    return true;
  }

  bool isFull() const {
    return size_ == blockSize_;
  }

 private:
  std::vector<Key> block_;
  unsigned size_;
  unsigned blockSize_;
};
