#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <cctype>

#include "BigNumber.h"
#include "BigInteger.h"
#include "BigRational.h"
#include "BigNumberException.h"

// Declaración anticipada de la plantilla de clases BigUnsigned
template <unsigned char Base > class BigUnsigned;

// Declaración anticipada de la plantilla de funciones que van a ser friend
template <unsigned char Base> BigUnsigned<Base> gcd(const BigUnsigned<Base>&, const BigUnsigned<Base>&);

// Definición de plantilla de clases BigUnsigned
template <unsigned char Base>
class BigUnsigned : public BigNumber<Base> {
 public:
  BigUnsigned(unsigned n = 0);
  BigUnsigned(const std::vector<unsigned char>&);
  BigUnsigned(const std::string&);
  BigUnsigned(const BigUnsigned&);
  BigUnsigned& operator=(const BigUnsigned&);

  const std::vector<unsigned char>& get_n() const { return n_; }

  bool operator==(const BigNumber<Base>&) const override;
  bool operator<(const BigNumber<Base>&) const override;

  bool is_zero() const override;
  friend BigUnsigned<Base> gcd<>(const BigUnsigned<Base>&, const BigUnsigned<Base>&);

  operator BigUnsigned<Base>() const override;
  operator BigInteger<Base>() const override;
  operator BigRational<Base>() const override;

  BigUnsigned& operator++();
  BigUnsigned operator++(int);
  BigUnsigned& operator--();
  BigUnsigned operator--(int);

  BigUnsigned operator%(const BigNumber<Base>&) const;

  BigNumber<Base>* clone() const override;

 private:
  std::vector<unsigned char> n_;

  BigNumber<Base>& add(const BigNumber<Base>&) const override;
  BigNumber<Base>& subtract(const BigNumber<Base>&) const override;
  BigNumber<Base>& multiply(const BigNumber<Base>&) const override;
  BigNumber<Base>& divide(const BigNumber<Base>&) const override;

  std::ostream& write(std::ostream&) const override;
  std::istream& read(std::istream&) override;
};

// Constructor a partir de un vector
template <unsigned char Base>
BigUnsigned<Base>::BigUnsigned(const std::vector<unsigned char>& n) : n_{n} {}

// Constructor a partir de una cadena
template <unsigned char Base>
BigUnsigned<Base>::BigUnsigned(const std::string& str) {
  if (str.empty()) throw BigNumberEmptyString();
  n_.reserve(str.length());
  for (int i = str.length() - 1; i >= 0; i--) {
    if (isdigit(str[i])) {
      if (str[i] - '0' >= Base) throw BigNumberBadDigit();
      n_.push_back(str[i] - '0');
    } else if (str[i] >= 'A' && str[i] <= 'Z') {
      if (str[i] - 'A' + 10 >= Base) throw BigNumberBadDigit();
      n_.push_back(str[i] - 'A' + 10);
    } else {
      throw BigNumberBadDigit();
    }
  }
  while (n_.size() > 1 && n_.back() == 0) {
    n_.pop_back();
  }
}

// Constructor a partir de números naturales
template <unsigned char Base>
BigUnsigned<Base>::BigUnsigned(unsigned n) {
  if (n == 0) n_.push_back(0);
  while (n > 0) {
    n_.push_back(n % Base);
    n = n / Base;
  }
}

// Constructor de copia
template <unsigned char Base>
BigUnsigned<Base>::BigUnsigned(const BigUnsigned<Base>& n) : n_{n.n_} {}

// Sobrecarga del operador de asignación
template <unsigned char Base>
BigUnsigned<Base>& BigUnsigned<Base>::operator=(const BigUnsigned<Base>& n) {
  n_ = n.n_;
  return *this;
}

// Sobrecarga del operador de comparación ==
template <unsigned char Base>
bool BigUnsigned<Base>::operator==(const BigNumber<Base>& number) const {
  const BigUnsigned<Base> n = static_cast<const BigUnsigned<Base>>(number);
  return n_ == n.n_;
}

// Sobrecarga del operador de comparación <
template <unsigned char Base>
bool BigUnsigned<Base>::operator<(const BigNumber<Base>& number) const {
  const BigUnsigned<Base> n = static_cast<const BigUnsigned<Base>>(number);
  const std::vector<unsigned char>& v1 = n_, v2 = n.n_;
  int size1 = v1.size(), size2 = v2.size();
  if (size1 != size2) return size1 < size2;
  for (int i = size1 - 1; i >= 0; i--) {
    if (v1[i] != v2[i]) return v1[i] < v2[i];
  }
  return false;
}

// Comprobar si un número es cero
template <unsigned char Base>
bool BigUnsigned<Base>::is_zero() const {
  return n_.size() == 1 && n_[0] == 0;
}

// Calcula el mcd de dos números naturales
template <unsigned char Base>
BigUnsigned<Base> gcd(const BigUnsigned<Base>& n1, const BigUnsigned<Base>& n2) {
  if (n1.is_zero() && n2.is_zero()) throw BigNumberGCDZeroZero();
  BigUnsigned<Base> zero(0), a = n1, b = n2;
  while (b > zero) {
    BigUnsigned<Base> temp = b;
    b = a % b;
    a = temp;
  }
  return a;
}

// Sobrecarga del operador de conversión a BigUnsigned
template <unsigned char Base>
BigUnsigned<Base>::operator BigUnsigned<Base>() const {
  return *this;
}

// Sobrecarga del operador de conversión a BigInteger
template <unsigned char Base>
BigUnsigned<Base>::operator BigInteger<Base>() const {
  return BigInteger<Base>(*this);
}

// Sobrecarga del operador de conversión a BigRational
template <unsigned char Base>
BigUnsigned<Base>::operator BigRational<Base>() const {
  return BigRational<Base>(BigInteger<Base>(*this));
}

// Sobrecarga del operador de pre-incremento
template <unsigned char Base>
BigUnsigned<Base>& BigUnsigned<Base>::operator++() {
  *this = *this + BigUnsigned<Base>(1);
  return *this;
}

// Sobrecarga del operador de post-incremento
template <unsigned char Base>
BigUnsigned<Base> BigUnsigned<Base>::operator++(int) {
  BigUnsigned<Base> tmp = *this;
  *this = *this + BigUnsigned<Base>(1);
  return tmp;
}

// Sobrecarga del operador de pre-decremento
template <unsigned char Base>
BigUnsigned<Base>& BigUnsigned<Base>::operator--() {
  if (*this > BigUnsigned<Base>(0)) *this = *this - BigUnsigned<Base>(1);
  return *this;
}

// Sobrecarga del operador de post-decremento
template <unsigned char Base>
BigUnsigned<Base> BigUnsigned<Base>::operator--(int) {
  if (*this == BigUnsigned<Base>(0)) return *this;
  BigUnsigned<Base> tmp = *this;
  *this = *this - BigUnsigned<Base>(1);
  return tmp;
}

// Sobrecarga del operador de módulo
template <unsigned char Base>
BigUnsigned<Base> BigUnsigned<Base>::operator%(const BigNumber<Base>& number) const {
  const BigUnsigned<Base> n = static_cast<const BigUnsigned<Base>>(number);
  if (number.is_zero()) throw BigNumberDivisionByZero();
  BigUnsigned<Base> result = *this;
  while (result >= n) {
    result = result - n;
  }
  return result;
}

// Devuelve una copia de sí mismo
template <unsigned char Base>
BigNumber<Base>* BigUnsigned<Base>::clone() const {
  return new BigUnsigned<Base>(*this);
}

// Operación de suma
template <unsigned char Base>
BigNumber<Base>& BigUnsigned<Base>::add(const BigNumber<Base>& number) const {
  const BigUnsigned<Base> n = static_cast<const BigUnsigned<Base>>(number);
  const std::vector<unsigned char>& v1 = n_, v2 = n.n_;
  int size1 = v1.size(), size2 = v2.size();
  int max_size = (size1 > size2) ? size1 : size2;
  std::vector<unsigned char> result;
  result.reserve(max_size + 1);
  unsigned char carry = 0;
  for (int i = 0; i < max_size; i++) {
    unsigned char tmp1 = (i < size1) ? v1[i] : 0;
    unsigned char tmp2 = (i < size2) ? v2[i] : 0;
    unsigned char sum = tmp1 + tmp2 + carry;
    carry = sum / Base;
    result.push_back(sum % Base);
  }
  if (carry > 0) result.push_back(carry);
  return *new BigUnsigned<Base>(result);
}

// Operación de resta
template <unsigned char Base>
BigNumber<Base>& BigUnsigned<Base>::subtract(const BigNumber<Base>& number) const {
  const BigUnsigned<Base> n = static_cast<const BigUnsigned<Base>>(number);
  if (*this < n) throw BigNumberImproperSubtraction();
  const std::vector<unsigned char>& v1 = n_, v2 = n.n_;
  int size1 = v1.size(), size2 = v2.size();
  std::vector<unsigned char> result;
  result.reserve(size1);
  unsigned char borrow = 0;
  for (int i = 0; i < size1; i++) {
    unsigned char tmp1 = v1[i], tmp2 = (i < size2) ? v2[i] : 0;
    if (tmp1 < tmp2 + borrow) {
      result.push_back(Base + tmp1 - tmp2 - borrow);
      borrow = 1;
    } else {
      result.push_back(tmp1 - tmp2 - borrow);
      borrow = 0;
    }
  }
  while (result.size() > 1 && result.back() == 0) {
    result.pop_back();
  }
  return *new BigUnsigned<Base>(result);
}

// Operación de multiplicación
template <unsigned char Base>
BigNumber<Base>& BigUnsigned<Base>::multiply(const BigNumber<Base>& number) const {
  const BigUnsigned<Base> n = static_cast<const BigUnsigned<Base>>(number);
  if (is_zero() || n.is_zero()) return *new BigUnsigned<Base>();
  BigUnsigned<Base> result(0);
  const BigUnsigned<Base>& tmp1 = (*this < n) ? *this : n;
  const BigUnsigned<Base>& tmp2 = (*this < n) ? n : *this;
  for (BigUnsigned<Base> i = 0; i < tmp1; i++) {
    result = result + tmp2;
  }
  return *new BigUnsigned<Base>(result);
}

// Operación de división
template <unsigned char Base>
BigNumber<Base>& BigUnsigned<Base>::divide(const BigNumber<Base>& number) const {
  const BigUnsigned<Base> n = static_cast<const BigUnsigned<Base>>(number);
  if (n.is_zero()) throw BigNumberDivisionByZero();
  BigUnsigned<Base> result(0), tmp = *this;
  while (tmp >= n) {
    tmp = tmp - n;
    result++;
  }
  return *new BigUnsigned<Base>(result);
}

// Operación de escritura
template <unsigned char Base>
std::ostream& BigUnsigned<Base>::write(std::ostream& os) const {
  const std::vector<unsigned char>& v = n_;
  for (int i = v.size() - 1; i >= 0; i--) {
    if (v[i] < 10) {
      os << (char)(v[i] + '0');
    } else {
      os << (char)(v[i] + 'A' - 10);
    }
  }
  os << 'u';
  return os;
}

// Operación de lectura
template <unsigned char Base>
std::istream& BigUnsigned<Base>::read(std::istream& is) {
  std::string str;
  is >> str;
  *this = BigUnsigned<Base>(str);
  return is;
}
