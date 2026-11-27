#pragma once

#include <iostream>
#include <string>
#include <stdexcept>

#include "BigUnsigned.h"
#include "BigInteger.h"

// Declaración anticipada de la plantilla de clases BigRational
template <unsigned char Base = 10> class BigRational;

// Declaración anticipada de las plantillas de funciones que van a ser friend
template <unsigned char Base> std::ostream& operator<<(std::ostream&, const BigRational<Base>&);
template <unsigned char Base> std::istream& operator>>(std::istream&, BigRational<Base>&);

// Definición de plantilla de clases BigRational
template <unsigned char Base>
class BigRational {
 public:
  BigRational(const BigInteger<Base>& n = BigInteger<Base>(0), const BigUnsigned<Base>& d = BigUnsigned<Base>(1));
  BigRational(const std::string&);
  BigRational(const BigRational&);
  BigRational& operator=(const BigRational&);

  bool operator==(const BigRational&) const;
  bool operator!=(const BigRational&) const;
  bool operator<(const BigRational&) const;
  bool operator>(const BigRational&) const;
  bool operator<=(const BigRational&) const;
  bool operator>=(const BigRational&) const;

  BigRational operator-() const;

  BigRational operator+(const BigRational&) const;
  BigRational operator-(const BigRational&) const;
  BigRational operator*(const BigRational&) const;
  BigRational operator/(const BigRational&) const;

  friend std::ostream& operator<< <>(std::ostream&, const BigRational<Base>&);
  friend std::istream& operator>> <>(std::istream&, BigRational<Base>&);

 private:
  BigInteger<Base> n_;
  BigUnsigned<Base> d_;
};

// Constructor a partir de numerador y denominador
template <unsigned char Base>
BigRational<Base>::BigRational(const BigInteger<Base>& n, const BigUnsigned<Base>& d) {
  if (d.is_zero()) throw std::invalid_argument("Error: División por cero");
  BigInteger<Base> tmp = gcd(n, BigInteger<Base>(d));
  n_ = n / tmp;
  d_ = d / tmp.get_n();
}

// Constructor a partir de una cadena
template <unsigned char Base>
BigRational<Base>::BigRational(const std::string& str) {
  size_t pos = str.find('/');
  if (pos != std::string::npos) {
    if (pos == 0 || pos == str.size() - 1) throw std::invalid_argument("Error: Formato incorrecto de entrada para un número racional");
    n_ = BigInteger<Base>(str.substr(0,pos));
    d_ = BigUnsigned<Base>(str.substr(pos + 1));
    if (d_.is_zero()) throw std::invalid_argument("Error: División por cero");
  } else {
    n_ = BigInteger<Base>(str);
    d_ = BigUnsigned<Base>(1);
  }
  BigInteger<Base> tmp = gcd(n_, BigInteger<Base>(d_));
  n_ = n_ / tmp;
  d_ = d_ / tmp.get_n();
}

// Constructor de copia
template <unsigned char Base>
BigRational<Base>::BigRational(const BigRational<Base>& r) : n_{r.n_}, d_{r.d_} {}

// Sobrecarga del operador de asignación
template <unsigned char Base>
BigRational<Base>& BigRational<Base>::operator=(const BigRational<Base>& r) {
  n_ = r.n_;
  d_ = r.d_;
  return *this;
}

// Sobrecarga del operador de comparación ==
template <unsigned char Base>
bool BigRational<Base>::operator==(const BigRational<Base>& r) const {
  return n_ == r.n_ && d_ == r.d_;
}

// Sobrecarga del operador de comparación !=
template <unsigned char Base>
bool BigRational<Base>::operator!=(const BigRational<Base>& r) const {
  return n_ != r.n_ || d_ != r.d_;
}

// Sobrecarga del operador de comparación <
template <unsigned char Base>
bool BigRational<Base>::operator<(const BigRational<Base>& r) const {
  return n_ * BigInteger<Base>(r.d_) < r.n_ * BigInteger<Base>(d_);
}

// Sobrecarga del operador de comparación >
template <unsigned char Base>
bool BigRational<Base>::operator>(const BigRational<Base>& r) const {
  return r < *this;
}

// Sobrecarga del operador de comparación <=
template <unsigned char Base>
bool BigRational<Base>::operator<=(const BigRational<Base>& r) const {
  return !(r < *this);
}

// Sobrecarga del operador de comparación >=
template <unsigned char Base>
bool BigRational<Base>::operator>=(const BigRational<Base>& r) const {
  return !(*this < r);
}

// Sobrecarga del operador de cambio de signo
template <unsigned char Base>
BigRational<Base> BigRational<Base>::operator-() const {
  BigRational<Base> tmp = *this;
  tmp.n_ = -tmp.n_;
  return tmp;
}

// Sobrecarga del operador de suma
template <unsigned char Base>
BigRational<Base> BigRational<Base>::operator+(const BigRational<Base>& r) const {
  return BigRational<Base>(n_ * BigInteger<Base>(r.d_) + BigInteger<Base>(d_) * r.n_, d_ * r.d_);
}

// Sobrecarga del operador de resta
template <unsigned char Base>
BigRational<Base> BigRational<Base>::operator-(const BigRational<Base>& r) const {
  return *this + (-r);
}

// Sobrecarga del operador de multiplicación
template <unsigned char Base>
BigRational<Base> BigRational<Base>::operator*(const BigRational<Base>& r) const {
  return BigRational<Base>(n_ * r.n_, d_ * r.d_);
}

// Sobrecarga del operador división
template <unsigned char Base>
BigRational<Base> BigRational<Base>::operator/(const BigRational<Base>& r) const {
  if (r.n_.is_zero()) throw std::runtime_error("Error: División por cero");
  BigInteger<Base> n = n_ * BigInteger<Base>(r.d_);
  BigInteger<Base> d = r.n_ * BigInteger<Base>(d_);
  return d.get_sign() ? BigRational<Base>(-n, d.get_n()) : BigRational<Base>(n, d.get_n());
}

// Sobrecarga del operador de salida
template <unsigned char Base>
std::ostream& operator<<(std::ostream& os, const BigRational<Base>& r) {
  os << r.n_;
  if (!(r.d_ == BigUnsigned<Base>(1))) os << '/' << r.d_;
  return os;
}

// Sobrecarga del operador de entrada
template <unsigned char Base>
std::istream& operator>>(std::istream& is, BigRational<Base>& r) {
  std::string str;
  is >> str;
  r = BigRational<Base>(str);
  return is;
}
