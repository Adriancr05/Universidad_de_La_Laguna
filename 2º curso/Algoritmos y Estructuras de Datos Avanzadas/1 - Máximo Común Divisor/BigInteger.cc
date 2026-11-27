#include "BigInteger.h"

// Constructor a partir de números enteros
BigInteger::BigInteger(int n) : sign_{n < 0} {
  n *= (n < 0) ? -1 : 1;
  n_ = BigUnsigned(n);
}

// Constructor a partir de un vector y un signo
BigInteger::BigInteger(const BigUnsigned& n, const bool sign) : n_{n}, sign_{sign} {}

BigInteger::BigInteger(const std::string& str) {
  if (str.empty()) throw std::invalid_argument("Error: Cadena vacía");
  if (str[0] == '+' || str[0] == '-') {
    sign_ = (str[0] == '-');
    n_ = BigUnsigned(str.substr(1));
  } else {
    sign_ = 0;
    n_ = BigUnsigned(str);
  }
}

// Constructor de cambio de tipo
BigInteger::BigInteger(const BigUnsigned& n) : n_{n}, sign_{0} {}

// Constructor de copia
BigInteger::BigInteger(const BigInteger& n) {
  n_ = n.n_;
  sign_ = n.sign_;
}

// Sobrecarga del operador de asignación
BigInteger& BigInteger::operator=(const BigInteger& n) {
  n_ = n.n_;
  sign_ = n.sign_;
  return *this;
}

// Sobrecarga del operador de comparación ==
bool BigInteger::operator==(const BigInteger& n) const {
  return n_ == n.n_ && sign_ == n.sign_;
}

// Sobrecarga del operador de cambio de signo
BigInteger BigInteger::operator-() const {
  BigInteger tmp = *this;
  tmp.sign_ = !tmp.sign_;
  return tmp;
}

// Sobrecarga del operador de pre-incremento
BigInteger& BigInteger::operator++() {
  *this = *this + BigInteger(1);
  return *this;
}

// Sobrecarga del operador de post-incremento
BigInteger BigInteger::operator++(int) {
  BigInteger tmp = *this;
  *this = *this + BigInteger(1);
  return tmp;
}

// Sobrecarga del operador de pre-decremento
BigInteger& BigInteger::operator--() {
  *this = *this - BigInteger(1);
  return *this;
}

// Sobrecarga del operador de post-decremento
BigInteger BigInteger::operator--(int) {
  BigInteger tmp = *this;
  *this = *this - BigInteger(1);
  return tmp;
}

// Sobrecarga del operador de salida
std::ostream& operator<<(std::ostream& os, const BigInteger& n) {
  if (n.get_sign() && !n.get_n().is_zero()) os << '-';
  os << n.get_n();
  return os;
}

// Sobrecarga del operador de entrada
std::istream& operator>>(std::istream& is, BigInteger& n) {
  std::string str;
  is >> str;
  n = BigInteger(str);
  return is;
}

// Sobrecarga del operador de comparación <
bool operator<(const BigInteger& n1, const BigInteger& n2) {
  if (n1.get_sign() && !n2.get_sign()) return true;
  if (!n1.get_sign() && n2.get_sign()) return false;
  if (!n1.get_sign()) return n1.get_n() < n2.get_n();
  return n1.get_n() > n2.get_n();
}

// Sobrecarga del operador de comparación >
bool operator>(const BigInteger& n1, const BigInteger& n2) {
  if (n1 == n2) return false;
  return !(n1 < n2);
}

// Sobrecarga del operador de comparación <=
bool operator<=(const BigInteger& n1, const BigInteger& n2) {
  return (n1 < n2) || (n1 == n2);
}

// Sobrecarga del operador de comparación >=
bool operator>=(const BigInteger& n1, const BigInteger& n2) {
  return (n1 > n2) || (n1 == n2);
}

// Sobrecarga del operador de suma
BigInteger operator+(const BigInteger& n1, const BigInteger& n2) {
  if (n1.get_sign() == n2.get_sign()) return BigInteger(n1.get_n() + n2.get_n(), n1.get_sign());
  if (n1.get_n() > n2.get_n())        return BigInteger(n1.get_n() - n2.get_n(), n1.get_sign());
  else                                return BigInteger(n2.get_n() - n1.get_n(), n2.get_sign());
}

// Sobrecarga del operador de resta
BigInteger operator-(const BigInteger& n1, const BigInteger& n2) {
  return n1 + (-n2);
}

// Sobrecarga del operador de multiplicación
BigInteger operator*(const BigInteger& n1, const BigInteger& n2) {
  return BigInteger(n1.get_n() * n2.get_n(), n1.get_sign() != n2.get_sign());
}

// Sobrecarga del operador división
BigInteger operator/(const BigInteger& n1, const BigInteger& n2) {
  return BigInteger(n1.get_n() / n2.get_n(), n1.get_sign() != n2.get_sign());
}

// Sobrecarga del operador de módulo
BigInteger operator%(const BigInteger& n1, const BigInteger& n2) {
  return BigInteger(n1.get_n() % n2.get_n(), n1.get_sign());
}
