#pragma once

#include <exception>

#include "SortingAlgorithms.h"
#include "SortingAlgorithmsTrace.h"

extern bool trace;

template <class Key>
class SortMethod {
 public:
  virtual ~SortMethod() {}
  virtual void Sort() = 0;
  virtual staticSequence<Key> get_s() const { return s_; };
 protected:
  staticSequence<Key> s_;
  explicit SortMethod(const staticSequence<Key>& s) : s_(s) {}
};

template <class Key>
class Insertion : public SortMethod<Key> {
 public:
  explicit Insertion(const staticSequence<Key>& s) : SortMethod<Key>(s) {}
  void Sort() override {
    if (trace) SortingAlgorithmsTrace::insertion<Key>(this->s_, this->s_.get_size());
    else       SortingAlgorithms::insertion<Key>(this->s_, this->s_.get_size());
  }
};

template <class Key>
class ShakeSort : public SortMethod<Key> {
 public:
  explicit ShakeSort(const staticSequence<Key>& s) : SortMethod<Key>(s) {}
  void Sort() override {
    if (trace) SortingAlgorithmsTrace::shake_sort<Key>(this->s_, this->s_.get_size());
    else       SortingAlgorithms::shake_sort<Key>(this->s_, this->s_.get_size());
  }
};

template <class Key>
class QuickSort : public SortMethod<Key> {
 public:
  explicit QuickSort(const staticSequence<Key>& s) : SortMethod<Key>(s), it_(1) {}
  void Sort() override {
    if (trace) SortingAlgorithmsTrace::quick_sort<Key>(this->s_, 0, this->s_.get_size() - 1, it_);
    else       SortingAlgorithms::quick_sort<Key>(this->s_, 0, this->s_.get_size() - 1);
  }
 private:
  int it_;
};

template <class Key>
class HeapSort : public SortMethod<Key> {
 public:
  explicit HeapSort(const staticSequence<Key>& s) : SortMethod<Key>(s) {}
  void Sort() override {
    if (trace) SortingAlgorithmsTrace::heap_sort<Key>(this->s_, this->s_.get_size());
    else       SortingAlgorithms::heap_sort<Key>(this->s_, this->s_.get_size());
  }
};

template <class Key>
class ShellSort : public SortMethod<Key> {
 public:
  ShellSort(const staticSequence<Key>& s, const double alpha) :
    SortMethod<Key>(s), alpha_(alpha) {
    if (alpha < 0 || alpha > 1) throw std::invalid_argument("Parámetro incorrecto, 0 < α < 1");
  }
  void Sort() override {
    if (trace) SortingAlgorithmsTrace::shell_sort<Key>(this->s_, this->s_.get_size(), alpha_);
    else       SortingAlgorithms::shell_sort<Key>(this->s_, this->s_.get_size(), alpha_);
  }
 private:
  double alpha_;
};
