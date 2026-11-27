#pragma once

#include <iostream>
#include <vector>
#include <string>

#include "BigNumber.h"
#include "BigUnsigned.h"
#include "BigInteger.h"
#include "BigNumberException.h"

// Declaración anticipada de las plantillas de clases para evitar dependencias circulares
template <unsigned char Base> class BigNumber;
template <unsigned char Base> class BigUnsigned;
template <unsigned char Base> class BigInteger;

// Definición de plantilla de clases BigRational
template <unsigned char Base>
class BigRational : public BigNumber<Base> {
 public:
  BigRational(const BigInteger<Base>& n = BigInteger<Base>(0), const BigUnsigned<Base>& d = BigUnsigned<Base>(1));
  BigRational(const std::string&);
  BigRational(const BigRational&);
  BigRational& operator=(const BigRational&);

  bool operator==(const BigNumber<Base>&) const override;
  bool operator<(const BigNumber<Base>&) const override;

  bool is_zero() const override;

  operator BigUnsigned<Base>() const override;
  operator BigInteger<Base>() const override;
  operator BigRational<Base>() const override;

  BigRational operator-() const;
  BigNumber<Base>& operator-(const BigNumber<Base>&) const;

  BigNumber<Base>* clone() const override;

 private:
  BigInteger<Base> n_;
  BigUnsigned<Base> d_;

  BigNumber<Base>& add(const BigNumber<Base>&) const override;
  BigNumber<Base>& subtract(const BigNumber<Base>&) const override;
  BigNumber<Base>& multiply(const BigNumber<Base>&) const override;
  BigNumber<Base>& divide(const BigNumber<Base>&) const override;

  std::ostream& write(std::ostream&) const override;
  std::istream& read(std::istream&) override;
};

// Constructor a partir de numerador y denominador
template <unsigned char Base>
BigRational<Base>::BigRational(const BigInteger<Base>& n, const BigUnsigned<Base>& d) {
  if (d.is_zero()) throw BigNumberDivisionByZero();
  BigUnsigned<Base> tmp = gcd(n.get_n(), d);
  n_ = n / tmp;
  d_ = d / tmp;
}

// Constructor a partir de una cadena
template <unsigned char Base>
BigRational<Base>::BigRational(const std::string& str) {
  size_t pos = str.find('/');
  if (pos != std::string::npos) {
    if (pos == 0 || pos == str.size() - 1) throw BigNumberWrongFormatRational();
    n_ = BigInteger<Base>(str.substr(0,pos));
    d_ = BigUnsigned<Base>(str.substr(pos + 1));
    if (d_.is_zero()) throw BigNumberDivisionByZero();
  } else {
    n_ = BigInteger<Base>(str);
    d_ = BigUnsigned<Base>(1);
  }
  BigUnsigned<Base> tmp = gcd(n_.get_n(), d_);
  n_ = n_ / tmp;
  d_ = d_ / tmp;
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
bool BigRational<Base>::operator==(const BigNumber<Base>& number) const {
  const BigRational<Base> n = static_cast<const BigRational<Base>>(number);
  return n_ == n.n_ && d_ == n.d_;
}

// Sobrecarga del operador de comparación <
template <unsigned char Base>
bool BigRational<Base>::operator<(const BigNumber<Base>& number) const {
  const BigRational<Base> n = static_cast<const BigRational<Base>>(number);
  return n_ * BigInteger<Base>(n.d_) < n.n_ * BigInteger<Base>(d_);
}

// Comprobar si un número es cero
template <unsigned char Base>
bool BigRational<Base>::is_zero() const {
  return n_.is_zero();
}

// Sobrecarga del operador de conversión a BigUnsigned
template <unsigned char Base>
BigRational<Base>::operator BigUnsigned<Base>() const {
  return BigUnsigned<Base>(n_.get_n() / d_);
}

// Sobrecarga del operador de conversión a BigInteger
template <unsigned char Base>
BigRational<Base>::operator BigInteger<Base>() const {
  return n_ / d_;
}

// Sobrecarga del operador de conversión a BigRational
template <unsigned char Base>
BigRational<Base>::operator BigRational<Base>() const {
  return *this;
}

// Sobrecarga del operador de cambio de signo
template <unsigned char Base>
BigRational<Base> BigRational<Base>::operator-() const {
  BigRational<Base> tmp = *this;
  tmp.n_ = -tmp.n_;
  return tmp;
}

// Sobrecarga del operador de resta
template <unsigned char Base>
BigNumber<Base>& BigRational<Base>::operator-(const BigNumber<Base>& n) const {
  return subtract(n);
}

// Devuelve una copia de sí mismo
template <unsigned char Base>
BigNumber<Base>* BigRational<Base>::clone() const {
  return new BigRational<Base>(*this);
}

// Operación de suma
template <unsigned char Base>
BigNumber<Base>& BigRational<Base>::add(const BigNumber<Base>& number) const {
  const BigRational<Base> n = static_cast<const BigRational<Base>>(number);
  return *new BigRational<Base>(n_ * BigInteger<Base>(n.d_) + BigInteger<Base>(d_) * n.n_, d_ * n.d_);
}

// Operación de resta
template <unsigned char Base>
BigNumber<Base>& BigRational<Base>::subtract(const BigNumber<Base>& number) const {
  const BigRational<Base> n = static_cast<const BigRational<Base>>(number);
  return *new BigRational<Base>(*this + -n);
}

// Operación de multiplicación
template <unsigned char Base>
BigNumber<Base>& BigRational<Base>::multiply(const BigNumber<Base>& number) const {
  const BigRational<Base> n = static_cast<const BigRational<Base>>(number);
  return *new BigRational<Base>(n_ * n.n_, d_ * n.d_);
}

// Operación de división
template <unsigned char Base>
BigNumber<Base>& BigRational<Base>::divide(const BigNumber<Base>& number) const {
  const BigRational<Base> r = static_cast<const BigRational<Base>>(number);
  if (r.is_zero()) throw BigNumberDivisionByZero();
  BigInteger<Base> n = n_ * BigInteger<Base>(r.d_);
  BigInteger<Base> d = r.n_ * BigInteger<Base>(d_);
  return d.get_sign() ? *new BigRational<Base>(-n, d.get_n()) : *new BigRational<Base>(n, d.get_n());
}

// Operación de escritura
template <unsigned char Base>
std::ostream& BigRational<Base>::write(std::ostream& os) const {
  if (n_.get_sign() && !is_zero()) os << '-';
  const std::vector<unsigned char>& v_n = n_.get_n().get_n();
  for (int i = v_n.size() - 1; i >= 0; i--) {
    if (v_n[i] < 10) {
      os << (char)(v_n[i] + '0');
    } else {
      os << (char)(v_n[i] + 'A' - 10);
    }
  }
  if (d_ != BigUnsigned<Base>(1)) {
    os << '/';
    const std::vector<unsigned char>& v_d = d_.get_n();
    for (int i = v_d.size() - 1; i >= 0; i--) {
      if (v_d[i] < 10) {
        os << (char)(v_d[i] + '0');
      } else {
        os << (char)(v_d[i] + 'A' - 10);
      }
    }
  }
  os << 'r';
  return os;
}

// Operación de lectura
template <unsigned char Base>
std::istream& BigRational<Base>::read(std::istream& is) {
  std::string str;
  is >> str;
  *this = BigRational<Base>(str);
  return is;
}
