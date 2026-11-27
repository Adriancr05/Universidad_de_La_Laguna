#pragma once

#include <iostream>
#include <string>

#include "BigUnsigned.h"
#include "BigInteger.h"
#include "BigRational.h"
#include "BigNumberException.h"

// Declaración anticipada de las plantillas de clases
template <unsigned char Base = 10> class BigNumber;
template <unsigned char Base = 10> class BigUnsigned;
template <unsigned char Base = 10> class BigInteger;
template <unsigned char Base = 10> class BigRational;

// Declaración anticipada de las plantillas de funciones que van a ser friend
template <unsigned char Base> std::ostream& operator<<(std::ostream&, const BigNumber<Base>&);
template <unsigned char Base> std::istream& operator>>(std::istream&, BigNumber<Base>&);

// Definición de plantilla de clases BigNumber
template <unsigned char Base>
class BigNumber {
 public:
  virtual ~BigNumber() {}

  virtual bool operator==(const BigNumber&) const = 0;
  bool operator!=(const BigNumber&) const;
  virtual bool operator<(const BigNumber&) const = 0;
  bool operator>(const BigNumber&) const;
  bool operator<=(const BigNumber&) const;
  bool operator>=(const BigNumber&) const;

  virtual bool is_zero() const = 0;

  virtual operator BigUnsigned<Base>() const = 0;
  virtual operator BigInteger<Base>() const = 0;
  virtual operator BigRational<Base>() const = 0;

  BigNumber& operator+(const BigNumber&) const;
  BigNumber& operator-(const BigNumber&) const;
  BigNumber& operator*(const BigNumber&) const;
  BigNumber& operator/(const BigNumber&) const;

  friend std::ostream& operator<< <>(std::ostream&, const BigNumber<Base>&);
  friend std::istream& operator>> <>(std::istream&, BigNumber<Base>&);

  virtual BigNumber* clone() const = 0;
  static BigNumber<Base>* create(const std::string&);

 protected:
  virtual BigNumber& add(const BigNumber&) const = 0;
  virtual BigNumber& subtract(const BigNumber&) const = 0;
  virtual BigNumber& multiply(const BigNumber&) const = 0;
  virtual BigNumber& divide(const BigNumber&) const = 0;

  virtual std::ostream& write(std::ostream&) const = 0;
  virtual std::istream& read(std::istream&) = 0;
};

// Sobrecarga del operador de comparación !=
template <unsigned char Base>
bool BigNumber<Base>::operator!=(const BigNumber<Base>& n) const {
  return !(*this == n);
}

// Sobrecarga del operador de comparación >
template <unsigned char Base>
bool BigNumber<Base>::operator>(const BigNumber<Base>& n) const {
  return n < *this;
}

// Sobrecarga del operador de comparación <=
template <unsigned char Base>
bool BigNumber<Base>::operator<=(const BigNumber<Base>& n) const {
  return !(n < *this);
}

// Sobrecarga del operador de comparación >=
template <unsigned char Base>
bool BigNumber<Base>::operator>=(const BigNumber<Base>& n) const {
  return !(*this < n);
}

// Sobrecarga del operador de suma
template <unsigned char Base>
BigNumber<Base>& BigNumber<Base>::operator+(const BigNumber<Base>& n) const {
  return add(n);
}

// Sobrecarga del operador de resta
template <unsigned char Base>
BigNumber<Base>& BigNumber<Base>::operator-(const BigNumber<Base>& n) const {
  return subtract(n);
}

// Sobrecarga del operador de multiplicación
template <unsigned char Base>
BigNumber<Base>& BigNumber<Base>::operator*(const BigNumber<Base>& n) const {
  return multiply(n);
}

// Sobrecarga del operador división
template <unsigned char Base>
BigNumber<Base>& BigNumber<Base>::operator/(const BigNumber<Base>& n) const {
  return divide(n);
}

// Sobrecarga del operador de salida
template <unsigned char Base>
std::ostream& operator<<(std::ostream& os, const BigNumber<Base>& n) {
  return n.write(os);
}

// Sobrecarga del operador de entrada
template <unsigned char Base>
std::istream& operator>>(std::istream& is, BigNumber<Base>& n) {
  return n.read(is);
}

// Crea un puntero al objeto correspondiente dada una cadena
template <unsigned char Base>
BigNumber<Base>* BigNumber<Base>::create(const std::string& str) {
  if (str.empty()) throw BigNumberEmptyString();
  switch (str.back()) {
    case 'u': return new BigUnsigned<Base>(str.substr(0, str.length() - 1));
    case 'i': return new BigInteger<Base>(str.substr(0, str.length() - 1));
    case 'r': return new BigRational<Base>(str.substr(0, str.length() - 1));
    default: throw BigNumberUnknownType();
  }
}
