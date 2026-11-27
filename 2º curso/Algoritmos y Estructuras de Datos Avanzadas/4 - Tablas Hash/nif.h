#pragma once

#include <cstdlib>

class nif {
public:
  nif() {
    srand(time(0));
    n_ = 10000000 + rand() % 90000000;
  }

  nif(const long n) : n_(n) {}

  operator long() const { return n_; };

  friend std::ostream& operator<<(std::ostream& os, const nif& n) {
    os << n.n_;
    return os;
  }

  friend std::istream& operator>>(std::istream& is, nif& n) {
    long tmp;
    is >> tmp;
    n = nif(tmp);
    return is;
  }

private:
  long n_;
};
