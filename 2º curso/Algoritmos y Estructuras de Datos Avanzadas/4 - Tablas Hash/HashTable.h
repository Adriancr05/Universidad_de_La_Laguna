#pragma once

#include "DispersionFunction.h"
#include "ExplorationFunction.h"
#include "Sequence.h"

template <class Key, class Container = staticSequence<Key>>
class HashTable : public Sequence<Key> {
 public:
  HashTable(const unsigned tableSize, const unsigned blockSize, const DispersionFunction<Key>& fd, const ExplorationFunction<Key>& fe);
  bool search(const Key& k) const override;
  bool insert(const Key& k) override;
 private:
  std::vector<Container> table_;
  unsigned tableSize_;
  unsigned blockSize_;
  const DispersionFunction<Key>& fd_;
  const ExplorationFunction<Key>& fe_;
};

template <class Key, class Container>
HashTable<Key, Container>::HashTable(const unsigned tableSize, const unsigned blockSize, const DispersionFunction<Key>& fd, const ExplorationFunction<Key>& fe) :
  table_(tableSize, blockSize),
  tableSize_(tableSize),
  blockSize_(blockSize),
  fd_(fd),
  fe_(fe) {
  if (tableSize_ == 0) throw std::invalid_argument("El tamaño de bloque no puede ser 0");
}

template <class Key, class Container>
bool HashTable<Key, Container>::search(const Key& k) const {
  for (int i = 0; i <= tableSize_; i++) {
    if (table_[(fd_(k) + fe_(k, i)) % tableSize_].search(k)) return true;
    if (!table_[(fd_(k) + fe_(k, i)) % tableSize_].isFull()) return false;
  }
  return false;
}

template <class Key, class Container>
bool HashTable<Key, Container>::insert(const Key& k) {
  for (size_t i = 0; i <= tableSize_; i++) {
    if (search(k)) return false;
    if (table_[(fd_(k) + fe_(k, i)) % tableSize_].insert(k)) return true;
  }
  return false;
}

template <class Key>
class HashTable<Key, dynamicSequence<Key>> : public Sequence<Key> {
 public:
  HashTable(const unsigned tableSize, const DispersionFunction<Key>& fd);
  bool search(const Key& k) const override;
  bool insert(const Key& k) override;
 private:
  std::vector<dynamicSequence<Key>> table_;
  unsigned tableSize_;
  const DispersionFunction<Key>& fd_;
};

template <class Key>
HashTable<Key, dynamicSequence<Key>>::HashTable(const unsigned tableSize, const DispersionFunction<Key>& fd) :
  table_(tableSize),
  tableSize_(tableSize),
  fd_(fd) {
  if (tableSize_ == 0) throw std::invalid_argument("El tamaño de bloque no puede ser 0");
}

template <class Key>
bool HashTable<Key, dynamicSequence<Key>>::search(const Key& k) const {
  return table_[fd_(k)].search(k);
}

template <class Key>
bool HashTable<Key, dynamicSequence<Key>>::insert(const Key& k) {
  if (search(k)) return false;
  return table_[fd_(k)].insert(k);
}
