#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>

class BigUnsigned {
public:
  BigUnsigned(unsigned n = 0);
  BigUnsigned(const std::vector<unsigned char>&);
  BigUnsigned(const std::string&);
  BigUnsigned(const BigUnsigned&);
  BigUnsigned& operator=(const BigUnsigned&);
  bool operator==(const BigUnsigned&) const;
  BigUnsigned& operator++();
  BigUnsigned operator++(int);
  BigUnsigned& operator--();
  BigUnsigned operator--(int);
  bool is_zero() const;
  const inline std::vector<unsigned char> get_n() const { return n_; }
private:
  std::vector<unsigned char> n_;
};

std::ostream& operator<<(std::ostream&, const BigUnsigned&);
std::istream& operator>>(std::istream&, BigUnsigned&);

bool operator<(const BigUnsigned&, const BigUnsigned&);
bool operator>(const BigUnsigned&, const BigUnsigned&);
bool operator<=(const BigUnsigned&, const BigUnsigned&);
bool operator>=(const BigUnsigned&, const BigUnsigned&);

BigUnsigned operator+(const BigUnsigned&, const BigUnsigned&);
BigUnsigned operator-(const BigUnsigned&, const BigUnsigned&);
BigUnsigned operator*(const BigUnsigned&, const BigUnsigned&);
BigUnsigned operator/(const BigUnsigned&, const BigUnsigned&);
BigUnsigned operator%(const BigUnsigned&, const BigUnsigned&);
