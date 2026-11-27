#pragma once

#include <cstdlib>

class nif {
 public:
  nif(const long n = 10000000 + rand() % 90000000) : n_(n) {}
  operator long() const { return n_; };
  friend std::ostream& operator<<(std::ostream& os, const nif& n);
  friend std::istream& operator>>(std::istream& is, nif& n);
 private:
  long n_;
};

std::ostream& operator<<(std::ostream& os, const nif& n) {
  os << n.n_;
  return os;
}

std::istream& operator>>(std::istream& is, nif& n) {
  long tmp;
  is >> tmp;
  n = nif(tmp);
  return is;
}
