#pragma once

#include <vector>
#include <iostream>
#include <algorithm>
#include <stdexcept>

template <class Key>
class Sequence {
 public:
  virtual ~Sequence() {}
  virtual bool search(const Key& k) const = 0;
  virtual bool insert(const Key& k) = 0;
  virtual Key& operator[](const int) = 0;
  virtual const Key& operator[](const int) const = 0;
};

template <class Key> class staticSequence;
template <class Key> std::ostream& operator<<(std::ostream&, const staticSequence<Key>&);
template <class Key> std::istream& operator>>(std::istream&, staticSequence<Key>&);

template <class Key>
class staticSequence : public Sequence<Key> {
 public:
  staticSequence(const unsigned);
  bool search(const Key&) const override;
  bool insert(const Key&) override;
  Key& operator[](const int) override;
  const Key& operator[](const int) const override;
  void swap(const unsigned, const unsigned);
  bool isFull() const;
  unsigned get_size() const;
  friend std::ostream& operator<< <>(std::ostream&, const staticSequence<Key>&);
  friend std::istream& operator>> <>(std::istream&, staticSequence<Key>&);
 private:
  std::vector<Key> v_;
  unsigned counter_;
  unsigned size_;
};

template <class Key>
staticSequence<Key>::staticSequence(const unsigned size) :
  v_(size), counter_(0), size_(size)  {
  if (size_ == 0) throw std::invalid_argument("El tamaño de bloque no puede ser 0");
}

template <class Key>
bool staticSequence<Key>::search(const Key& k) const {
  return std::find(v_.begin(), v_.end(), k) != v_.end();
}

template <class Key>
bool staticSequence<Key>::insert(const Key& k) {
  if (isFull()) return false;
  v_[counter_++] = k;
  return true;
}

template <class Key>
Key& staticSequence<Key>::operator[](const int i) {
  return v_[i];
}

template <class Key>
const Key& staticSequence<Key>::operator[](const int i) const {
  return v_[i];
}

template <class Key>
void staticSequence<Key>::swap(const unsigned i, const unsigned j) {
  std::swap(v_[i], v_[j]);
}


template <class Key>
bool staticSequence<Key>::isFull() const {
  return counter_ == size_;
}

template <class Key>
unsigned staticSequence<Key>::get_size() const {
  return size_;
}

template <class Key>
std::ostream& operator<<(std::ostream& os, const staticSequence<Key>& s) {
  for (size_t i = 0; i < s.size_; i++) {
    os << s[i] << ' ';
  }
  return os;
}

template <class Key>
std::istream& operator>>(std::istream& is, staticSequence<Key>& s) {
  Key tmp;
  s.v_.clear();
  for (unsigned i = 0; i < s.size_; i++) {
    is >> tmp;
    s.v_.push_back(tmp);
  }
  s.counter_ = 0;
  return is;
}
