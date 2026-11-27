#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <stdexcept>

#include "BigUnsigned.h"

// Declaración anticipada de la plantilla de clases BigInteger
template <unsigned char Base = 10> class BigInteger;

// Declaración anticipada de las plantillas de funciones que van a ser friend
template <unsigned char Base> std::ostream& operator<<(std::ostream&, const BigInteger<Base>&);
template <unsigned char Base> std::istream& operator>>(std::istream&, BigInteger<Base>&);
template <unsigned char Base> BigInteger<Base> gcd(const BigInteger<Base>&, const BigInteger<Base>&);

// Definición de plantilla de clases BigInteger
template <unsigned char Base>
class BigInteger {
 public:
  BigInteger(int n = 0);
  BigInteger(const BigUnsigned<Base>&, const bool sign = 0);
  BigInteger(const std::string&);
  BigInteger(const BigInteger&);
  BigInteger& operator=(const BigInteger&);

  bool operator==(const BigInteger&) const;
  bool operator!=(const BigInteger&) const;
  bool operator<(const BigInteger&) const;
  bool operator>(const BigInteger&) const;
  bool operator<=(const BigInteger&) const;
  bool operator>=(const BigInteger&) const;

  BigInteger operator-() const;
  BigInteger& operator++();
  BigInteger operator++(int);
  BigInteger& operator--();
  BigInteger operator--(int);

  BigInteger<Base> operator+(const BigInteger&) const;
  BigInteger<Base> operator-(const BigInteger&) const;
  BigInteger<Base> operator*(const BigInteger&) const;
  BigInteger<Base> operator/(const BigInteger&) const;
  BigInteger<Base> operator%(const BigInteger&) const;

  friend std::ostream& operator<< <>(std::ostream&, const BigInteger<Base>&);
  friend std::istream& operator>> <>(std::istream&, BigInteger<Base>&);

  const BigUnsigned<Base>& get_n() const { return n_; }
  bool get_sign() const { return sign_; }

  bool is_zero() const;

 private:
  BigUnsigned<Base> n_;
  bool sign_;
  friend BigInteger<Base> gcd<>(const BigInteger<Base>&, const BigInteger<Base>&);
};

// Constructor a partir de números enteros
template <unsigned char Base>
BigInteger<Base>::BigInteger(int n) : sign_{n < 0} {
  n = std::abs(n);
  n_ = BigUnsigned<Base>(n);
}

// Constructor a partir de un BigUnsigned y un signo, también sirve de constructor de cambio de tipo
template <unsigned char Base>
BigInteger<Base>::BigInteger(const BigUnsigned<Base>& n, const bool sign) : n_{n}, sign_{sign} {}

// Constructor a partir de una cadena
template <unsigned char Base>
BigInteger<Base>::BigInteger(const std::string& str) {
  if (str.empty()) throw std::invalid_argument("Error: Cadena vacía");
  if (str[0] == '+' || str[0] == '-') {
    sign_ = (str[0] == '-');
    n_ = BigUnsigned<Base>(str.substr(1));
  } else {
    sign_ = 0;
    n_ = BigUnsigned<Base>(str);
  }
}

// Constructor de copia
template <unsigned char Base>
BigInteger<Base>::BigInteger(const BigInteger<Base>& n) : n_{n.n_}, sign_{n.sign_} {}

// Sobrecarga del operador de asignación
template <unsigned char Base>
BigInteger<Base>& BigInteger<Base>::operator=(const BigInteger<Base>& n) {
  n_ = n.n_;
  sign_ = n.sign_;
  return *this;
}

// Sobrecarga del operador de comparación ==
template <unsigned char Base>
bool BigInteger<Base>::operator==(const BigInteger<Base>& n) const {
  return n_ == n.n_ && sign_ == n.sign_;
}

// Sobrecarga del operador de comparación !=
template <unsigned char Base>
bool BigInteger<Base>::operator!=(const BigInteger<Base>& n) const {
  return n_ != n.n_ || sign_ != n.sign_;
}

// Sobrecarga del operador de comparación <
template <unsigned char Base>
bool BigInteger<Base>::operator<(const BigInteger<Base>& n) const {
  if (sign_ && !n.sign_) return true;
  if (!sign_ && n.sign_) return false;
  if (!sign_) return n_ < n.n_;
  return n_ > n.n_;
}

// Sobrecarga del operador de comparación >
template <unsigned char Base>
bool BigInteger<Base>::operator>(const BigInteger<Base>& n) const {
  return n < *this;
}

// Sobrecarga del operador de comparación <=
template <unsigned char Base>
bool BigInteger<Base>::operator<=(const BigInteger<Base>& n) const {
  return !(n < *this);
}

// Sobrecarga del operador de comparación >=
template <unsigned char Base>
bool BigInteger<Base>::operator>=(const BigInteger<Base>& n) const {
  return !(*this < n);
}

// Sobrecarga del operador de cambio de signo
template <unsigned char Base>
BigInteger<Base> BigInteger<Base>::operator-() const {
  BigInteger<Base> tmp = *this;
  tmp.sign_ = !tmp.sign_;
  return tmp;
}

// Sobrecarga del operador de pre-incremento
template <unsigned char Base>
BigInteger<Base>& BigInteger<Base>::operator++() {
  *this = *this + BigInteger<Base>(1);
  return *this;
}

// Sobrecarga del operador de post-incremento
template <unsigned char Base>
BigInteger<Base> BigInteger<Base>::operator++(int) {
  BigInteger<Base> tmp = *this;
  *this = *this + BigInteger<Base>(1);
  return tmp;
}

// Sobrecarga del operador de pre-decremento
template <unsigned char Base>
BigInteger<Base>& BigInteger<Base>::operator--() {
  *this = *this - BigInteger<Base>(1);
  return *this;
}

// Sobrecarga del operador de post-decremento
template <unsigned char Base>
BigInteger<Base> BigInteger<Base>::operator--(int) {
  BigInteger<Base> tmp = *this;
  *this = *this - BigInteger<Base>(1);
  return tmp;
}

// Sobrecarga del operador de suma
template <unsigned char Base>
BigInteger<Base> BigInteger<Base>::operator+(const BigInteger<Base>& n) const {
  if (sign_ == n.sign_) return BigInteger<Base>(n_ + n.n_, sign_);
  if (n_ > n.n_)        return BigInteger<Base>(n_ - n.n_, sign_);
  else                  return BigInteger<Base>(n.n_ - n_, n.sign_);
}

// Sobrecarga del operador de resta
template <unsigned char Base>
BigInteger<Base> BigInteger<Base>::operator-(const BigInteger<Base>& n) const {
  return *this + (-n);
}

// Sobrecarga del operador de multiplicación
template <unsigned char Base>
BigInteger<Base> BigInteger<Base>::operator*(const BigInteger<Base>& n) const {
  return BigInteger<Base>(n_ * n.n_, sign_ != n.sign_);
}

// Sobrecarga del operador división
template <unsigned char Base>
BigInteger<Base> BigInteger<Base>::operator/(const BigInteger<Base>& n) const {
  return BigInteger<Base>(n_ / n.n_, sign_ != n.sign_);
}

// Sobrecarga del operador de módulo
template <unsigned char Base>
BigInteger<Base> BigInteger<Base>::operator%(const BigInteger<Base>& n) const {
  return BigInteger<Base>(n_ % n.n_, sign_);
}

// Sobrecarga del operador de salida
template <unsigned char Base>
std::ostream& operator<<(std::ostream& os, const BigInteger<Base>& n) {
  if (n.sign_ && !n.is_zero()) os << '-';
  os << n.n_;
  return os;
}

// Sobrecarga del operador de entrada
template <unsigned char Base>
std::istream& operator>>(std::istream& is, BigInteger<Base>& n) {
  std::string str;
  is >> str;
  n = BigInteger<Base>(str);
  return is;
}

// Comprobar si un número es cero
template <unsigned char Base>
bool BigInteger<Base>::is_zero() const {
  return n_.is_zero();
}

// Calcula el mcd de dos números enteros
template <unsigned char Base>
BigInteger<Base> gcd(const BigInteger<Base>& n1, const BigInteger<Base>& n2) {
  if (n1.is_zero() && n2.is_zero()) throw std::invalid_argument("Error: No se puede calcular mcd(0, 0)");
  BigInteger<Base> zero(0);
  BigInteger<Base> a = n1.sign_ ? -n1 : n1;
  BigInteger<Base> b = n2.sign_ ? -n2 : n2;
  while (b > zero) {
    BigInteger<Base> temp = b;
    b = a % b;
    a = temp;
  }
  return a;
}

// Especificación de plantilla para números en binario puro
template <> class BigInteger<2> {
 public:
  BigInteger(int n = 0);
  BigInteger(const std::vector<bool>&);
  BigInteger(const BigUnsigned<2>&, const bool sign = 0);
  BigInteger(const std::string&);
  BigInteger(const BigInteger&);
  BigInteger& operator=(const BigInteger&);

  bool operator==(const BigInteger&) const;
  bool operator!=(const BigInteger&) const;
  bool operator<(const BigInteger&) const;
  bool operator>(const BigInteger&) const;
  bool operator<=(const BigInteger&) const;
  bool operator>=(const BigInteger&) const;

  BigInteger operator-() const;
  BigInteger& operator++();
  BigInteger operator++(int);
  BigInteger& operator--();
  BigInteger operator--(int);

  BigInteger<2> operator+(const BigInteger&) const;
  BigInteger<2> operator-(const BigInteger&) const;
  BigInteger<2> operator*(const BigInteger&) const;
  BigInteger<2> operator/(const BigInteger&) const;
  BigInteger<2> operator%(const BigInteger&) const;

  friend std::ostream& operator<< <>(std::ostream&, const BigInteger<2>&);
  friend std::istream& operator>> <>(std::istream&, BigInteger<2>&);

  bool get_sign() const { return n_.back(); }
  BigUnsigned<2> get_n() const;

  bool is_zero() const;

 private:
  std::vector<bool> n_;
  void C2();
  friend BigInteger<2> gcd<>(const BigInteger<2>&, const BigInteger<2>&);
};

// Constructor a partir de números enteros
BigInteger<2>::BigInteger(int n) : BigInteger<2>{BigUnsigned<2>(std::abs(n)), n < 0} {}

// Constructor a partir de un vector
BigInteger<2>::BigInteger(const std::vector<bool>& n) : n_{n} {}

// Constructor a partir de un BigUnsigned y un signo, también sirve de constructor de cambio de tipo
BigInteger<2>::BigInteger(const BigUnsigned<2>& n, const bool sign) {
  n_ = n.get_n();
  if (!n.is_zero()) {
    n_.push_back(0);
    if (sign) C2();
  }
}

// Constructor a partir de una cadena
BigInteger<2>::BigInteger(const std::string& str) {
  if (str.empty()) throw std::invalid_argument("Error: Cadena vacía");
  if (str[0] == '+' || str[0] == '-') {
    *this = BigInteger<2>(BigUnsigned<2>(str.substr(1)), str[0] == '-');
  } else {
    *this = BigInteger<2>(BigUnsigned<2>(str));
  }
}

// Constructor de copia
BigInteger<2>::BigInteger(const BigInteger<2>& n) : n_{n.n_} {}

// Sobrecarga del operador de asignación
BigInteger<2>& BigInteger<2>::operator=(const BigInteger<2>& n) {
  n_ = n.n_;
  return *this;
}

// Sobrecarga del operador de comparación ==
bool BigInteger<2>::operator==(const BigInteger<2>& n) const {
  return n_ == n.n_;
}

// Sobrecarga del operador de comparación !=
bool BigInteger<2>::operator!=(const BigInteger<2>& n) const {
  return n_ != n.n_;
}

// Sobrecarga del operador de comparación <
bool BigInteger<2>::operator<(const BigInteger<2>& n) const {
  if (get_sign() && !n.get_sign()) return true;
  if (!get_sign() && n.get_sign()) return false;
  if (!get_sign()) return BigUnsigned<2>(n_) < BigUnsigned<2>(n.n_);
  return BigUnsigned<2>(n_) > BigUnsigned<2>(n.n_);
}

// Sobrecarga del operador de comparación >
bool BigInteger<2>::operator>(const BigInteger<2>& n) const {
  return n < *this;
}

// Sobrecarga del operador de comparación <=
bool BigInteger<2>::operator<=(const BigInteger<2>& n) const {
  return !(n < *this);
}

// Sobrecarga del operador de comparación >=
bool BigInteger<2>::operator>=(const BigInteger<2>& n) const {
  return !(*this < n);
}

// Sobrecarga del operador de cambio de signo
BigInteger<2> BigInteger<2>::operator-() const {
  BigInteger<2> tmp = *this;
  tmp.C2();
  return tmp;
}

// Sobrecarga del operador de pre-incremento
BigInteger<2>& BigInteger<2>::operator++() {
  *this = *this + BigInteger<2>(1);
  return *this;
}

// Sobrecarga del operador de post-incremento
BigInteger<2> BigInteger<2>::operator++(int) {
  BigInteger<2> tmp = *this;
  *this = *this + BigInteger<2>(1);
  return tmp;
}

// Sobrecarga del operador de pre-decremento
BigInteger<2>& BigInteger<2>::operator--() {
  *this = *this - BigInteger<2>(1);
  return *this;
}

// Sobrecarga del operador de post-decremento
BigInteger<2> BigInteger<2>::operator--(int) {
  BigInteger<2> tmp = *this;
  *this = *this - BigInteger<2>(1);
  return tmp;
}

// Sobrecarga del operador de suma
BigInteger<2> BigInteger<2>::operator+(const BigInteger<2>& n) const {
  if (*this == -n) return BigInteger<2>();
  std::vector<bool> v1 = n_, v2 = n.n_;
  bool sign1 = v1.back();
  bool sign2 = v2.back();
  while (v1.size() < v2.size()) v1.push_back(sign1);
  while (v2.size() < v1.size()) v2.push_back(sign2);
  v1.push_back(sign1);
  v2.push_back(sign2);
  std::vector<bool> result(v1.size());
  bool carry = 0;
  for (size_t i = 0; i < v1.size(); ++i) {
    result[i] = v1[i] ^ v2[i] ^ carry;
    carry = (v1[i] && v2[i]) || (carry && (v1[i] || v2[i]));
  }
  return BigInteger<2>(result);
}

// Sobrecarga del operador de resta
BigInteger<2> BigInteger<2>::operator-(const BigInteger<2>& n) const {
  return *this + (-n);
}

// Sobrecarga del operador de multiplicación
BigInteger<2> BigInteger<2>::operator*(const BigInteger<2>& n) const {
  return BigInteger<2>(get_n() * n.get_n(), get_sign() != n.get_sign());
}

// Sobrecarga del operador división
BigInteger<2> BigInteger<2>::operator/(const BigInteger<2>& n) const {
  return BigInteger<2>(get_n() / n.get_n(), get_sign() != n.get_sign());
}

// Sobrecarga del operador de módulo
BigInteger<2> BigInteger<2>::operator%(const BigInteger<2>& n) const {
  return BigInteger<2>(get_n() % n.get_n(), get_sign());
}

// Sobrecarga del operador de salida
template <> std::ostream& operator<<(std::ostream& os, const BigInteger<2>& n) {
  std::vector<bool> v;
  if (n.get_sign()) {
    os << '-';
    BigInteger<2> tmp = -n;
    v = tmp.n_;
  } else {
    v = n.n_;
  }
  while (v.size() > 1 && v.back() == 0) {
    v.pop_back();
  }
  for (int i = v.size() - 1; i >= 0; i--) {
    os << v[i];
  }
  return os;
}

// Sobrecarga del operador de entrada
template <> std::istream& operator>>(std::istream& is, BigInteger<2>& n) {
  std::string str;
  is >> str;
  n = BigInteger<2>(str);
  return is;
}

// Getter que devuelve el número sin signo
BigUnsigned<2> BigInteger<2>::get_n() const {
  std::vector<bool> v = get_sign() ? (-*this).n_ : n_;
  v.pop_back();
  return BigUnsigned<2>(v);
}

// Comprobar si un número es cero
bool BigInteger<2>::is_zero() const {
  return n_.size() == 1 && !n_[0];
}

// Complementa un número en C2
void BigInteger<2>::C2() {
  int size = n_.size(), tmp = size;
  for (int i = 0; i < size; i++) {
    if (n_[i]) {
      tmp = i;
      break;
    }
  }
  for (int i = tmp + 1; i < size; i++) {
    n_[i] = !n_[i];
  }
}

// Calcula el mcd de dos números enteros
template <> BigInteger<2> gcd(const BigInteger<2>& n1, const BigInteger<2>& n2) {
  if (n1.is_zero() && n2.is_zero()) throw std::invalid_argument("Error: No se puede calcular mcd(0, 0)");
  BigInteger<2> zero(0);
  BigInteger<2> a = n1.get_sign() ? -n1 : n1;
  BigInteger<2> b = n2.get_sign() ? -n2 : n2;
  while (b > zero) {
    BigInteger<2> temp = b;
    b = a % b;
    a = temp;
  }
  return a;
}
