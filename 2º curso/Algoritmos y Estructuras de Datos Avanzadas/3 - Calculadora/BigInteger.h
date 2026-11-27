#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <cmath>

#include "BigNumber.h"
#include "BigUnsigned.h"
#include "BigRational.h"
#include "BigNumberException.h"

// Definición de plantilla de clases BigInteger
template <unsigned char Base>
class BigInteger : public BigNumber<Base> {
 public:
  BigInteger(int n = 0);
  BigInteger(const BigUnsigned<Base>&, const bool sign = 0);
  BigInteger(const std::string&);
  BigInteger(const BigInteger&);
  BigInteger& operator=(const BigInteger&);

  bool operator==(const BigNumber<Base>&) const override;
  bool operator<(const BigNumber<Base>&) const override;

  bool is_zero() const override;

  operator BigUnsigned<Base>() const override;
  operator BigInteger<Base>() const override;
  operator BigRational<Base>() const override;

  BigInteger operator-() const;
  BigInteger& operator++();
  BigInteger operator++(int);
  BigInteger& operator--();
  BigInteger operator--(int);

  BigNumber<Base>& operator-(const BigNumber<Base>&) const;
  BigInteger operator%(const BigNumber<Base>&) const;

  const BigUnsigned<Base>& get_n() const { return n_; }
  bool get_sign() const { return sign_; }

  BigNumber<Base>* clone() const override;

 private:
  BigUnsigned<Base> n_;
  bool sign_;

  BigNumber<Base>& add(const BigNumber<Base>&) const override;
  BigNumber<Base>& subtract(const BigNumber<Base>&) const override;
  BigNumber<Base>& multiply(const BigNumber<Base>&) const override;
  BigNumber<Base>& divide(const BigNumber<Base>&) const override;

  std::ostream& write(std::ostream&) const override;
  std::istream& read(std::istream&) override;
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
  if (str.empty()) throw BigNumberEmptyString();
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
bool BigInteger<Base>::operator==(const BigNumber<Base>& number) const {
  const BigInteger<Base> n = static_cast<const BigInteger<Base>>(number);
  return n_ == n.n_ && sign_ == n.sign_;
}

// Sobrecarga del operador de comparación <
template <unsigned char Base>
bool BigInteger<Base>::operator<(const BigNumber<Base>& number) const {
  const BigInteger<Base> n = static_cast<const BigInteger<Base>>(number);
  if (sign_ && !n.sign_) return true;
  if (!sign_ && n.sign_) return false;
  if (!sign_) return n_ < n.n_;
  return n_ > n.n_;
}

// Comprobar si un número es cero
template <unsigned char Base>
bool BigInteger<Base>::is_zero() const {
  return n_.is_zero();
}

// Sobrecarga del operador de conversión a BigUnsigned
template <unsigned char Base>
BigInteger<Base>::operator BigUnsigned<Base>() const {
  return n_;
}

// Sobrecarga del operador de conversión a BigInteger
template <unsigned char Base>
BigInteger<Base>::operator BigInteger<Base>() const {
  return *this;
}

// Sobrecarga del operador de conversión a BigRational
template <unsigned char Base>
BigInteger<Base>::operator BigRational<Base>() const {
  return BigRational<Base>(*this);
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

// Sobrecarga del operador de resta
template <unsigned char Base>
BigNumber<Base>& BigInteger<Base>::operator-(const BigNumber<Base>& n) const {
  return subtract(n);
}

// Sobrecarga del operador de módulo
template <unsigned char Base>
BigInteger<Base> BigInteger<Base>::operator%(const BigNumber<Base>& number) const {
  const BigInteger<Base> n = static_cast<const BigInteger<Base>>(number);
  return BigInteger<Base>(n_ % n.n_, sign_);
}

// Devuelve una copia de sí mismo
template <unsigned char Base>
BigNumber<Base>* BigInteger<Base>::clone() const {
  return new BigInteger<Base>(*this);
}

// Operación de suma
template <unsigned char Base>
BigNumber<Base>& BigInteger<Base>::add(const BigNumber<Base>& number) const {
  const BigInteger<Base> n = static_cast<const BigInteger<Base>>(number);
  if (sign_ == n.sign_) return *new BigInteger<Base>(n_ + n.n_, sign_);
  if (n_ > n.n_)        return *new BigInteger<Base>(n_ - n.n_, sign_);
  else                  return *new BigInteger<Base>(n.n_ - n_, n.sign_);
}

// Operación de resta
template <unsigned char Base>
BigNumber<Base>& BigInteger<Base>::subtract(const BigNumber<Base>& number) const {
  const BigInteger<Base> n = static_cast<const BigInteger<Base>>(number);
  return *new BigInteger<Base>(*this + -n);
}

// Operación de multiplicación
template <unsigned char Base>
BigNumber<Base>& BigInteger<Base>::multiply(const BigNumber<Base>& number) const {
  const BigInteger<Base> n = static_cast<const BigInteger<Base>>(number);
  return *new BigInteger<Base>(n_ * n.n_, sign_ != n.sign_);
}

// Operación de división
template <unsigned char Base>
BigNumber<Base>& BigInteger<Base>::divide(const BigNumber<Base>& number) const {
  const BigInteger<Base> n = static_cast<const BigInteger<Base>>(number);
  return *new BigInteger<Base>(n_ / n.n_, sign_ != n.sign_);
}

// Operación de escritura
template <unsigned char Base>
std::ostream& BigInteger<Base>::write(std::ostream& os) const {
  if (sign_ && !is_zero()) os << '-';
  const std::vector<unsigned char>& v = n_.get_n();
  for (int i = v.size() - 1; i >= 0; i--) {
    if (v[i] < 10) {
      os << (char)(v[i] + '0');
    } else {
      os << (char)(v[i] + 'A' - 10);
    }
  }
  os << 'i';
  return os;
}

// Operación de lectura
template <unsigned char Base>
std::istream& BigInteger<Base>::read(std::istream& is) {
  std::string str;
  is >> str;
  *this = BigInteger<Base>(str);
  return is;
}
