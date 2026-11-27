#pragma once

#include <iostream>
#include <string>

#include "BigUnsigned.h"

class BigInteger {
public:
  BigInteger(int n = 0);
  BigInteger(const BigUnsigned&, const bool);
  BigInteger(const std::string&);
  BigInteger(const BigUnsigned&);
  BigInteger(const BigInteger&);
  BigInteger& operator=(const BigInteger&);
  bool operator==(const BigInteger&) const;
  BigInteger operator-() const;
  BigInteger& operator++();
  BigInteger operator++(int);
  BigInteger& operator--();
  BigInteger operator--(int);
  const inline BigUnsigned get_n() const { return n_; }
  const inline bool get_sign() const { return sign_; }
private:
  BigUnsigned n_;
  bool sign_;
};

std::ostream& operator<<(std::ostream&, const BigInteger&);
std::istream& operator>>(std::istream&, BigInteger&);

bool operator<(const BigInteger&, const BigInteger&);
bool operator>(const BigInteger&, const BigInteger&);
bool operator<=(const BigInteger&, const BigInteger&);
bool operator>=(const BigInteger&, const BigInteger&);

BigInteger operator+(const BigInteger&, const BigInteger&);
BigInteger operator-(const BigInteger&, const BigInteger&);
BigInteger operator*(const BigInteger&, const BigInteger&);
BigInteger operator/(const BigInteger&, const BigInteger&);
BigInteger operator%(const BigInteger&, const BigInteger&);
