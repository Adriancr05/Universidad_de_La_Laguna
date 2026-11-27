#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>

// Declaración anticipada de la plantilla de clases BigUnsigned
template <unsigned char Base = 10> class BigUnsigned;

// Declaración anticipada de las plantillas de funciones que van a ser friend
template <unsigned char Base> std::ostream& operator<<(std::ostream&, const BigUnsigned<Base>&);
template <unsigned char Base> std::istream& operator>>(std::istream&, BigUnsigned<Base>&);

// Definición de plantilla de clases BigUnsigned
template <unsigned char Base>
class BigUnsigned {
 public:
  BigUnsigned(unsigned n = 0);
  BigUnsigned(const std::vector<unsigned char>&);
  BigUnsigned(const std::string&);
  BigUnsigned(const BigUnsigned&);
  BigUnsigned& operator=(const BigUnsigned&);

  bool operator==(const BigUnsigned&) const;
  bool operator!=(const BigUnsigned&) const;
  bool operator<(const BigUnsigned&) const;
  bool operator>(const BigUnsigned&) const;
  bool operator<=(const BigUnsigned&) const;
  bool operator>=(const BigUnsigned&) const;

  BigUnsigned& operator++();
  BigUnsigned operator++(int);
  BigUnsigned& operator--();
  BigUnsigned operator--(int);

  BigUnsigned operator+(const BigUnsigned&) const;
  BigUnsigned operator-(const BigUnsigned&) const;
  BigUnsigned operator*(const BigUnsigned&) const;
  BigUnsigned operator/(const BigUnsigned&) const;
  BigUnsigned operator%(const BigUnsigned&) const;

  friend std::ostream& operator<< <>(std::ostream&, const BigUnsigned<Base>&);
  friend std::istream& operator>> <>(std::istream&, BigUnsigned<Base>&);

  bool is_zero() const;

 private:
  std::vector<unsigned char> n_;
};

// Constructor a partir de números naturales
template <unsigned char Base>
BigUnsigned<Base>::BigUnsigned(unsigned n) {
  if (n == 0) n_.push_back(0);
  while (n > 0) {
    n_.push_back(n % Base);
    n = n / Base;
  }
}

// Constructor a partir de un vector
template <unsigned char Base>
BigUnsigned<Base>::BigUnsigned(const std::vector<unsigned char>& n) : n_{n} {}

// Constructor a partir de una cadena
template <unsigned char Base>
BigUnsigned<Base>::BigUnsigned(const std::string& str) {
  if (str.empty()) throw std::invalid_argument("Error: Cadena vacía");
  n_.reserve(str.length());
  for (int i = str.length() - 1; i >= 0; i--) {
    if (isdigit(str[i])) {
      if (str[i] - '0' >= Base) throw std::invalid_argument("Error: Entrada no válida");
      n_.push_back(str[i] - '0');
    } else if (str[i] >= 'A' && str[i] <= 'Z') {
      if (str[i] - 'A' + 10 >= Base) throw std::invalid_argument("Error: Entrada no válida");
      n_.push_back(str[i] - 'A' + 10);
    } else {
      throw std::invalid_argument("Error: Entrada no válida");
    }
  }
  while (n_.size() > 1 && n_.back() == 0) {
    n_.pop_back();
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
bool BigUnsigned<Base>::operator==(const BigUnsigned<Base>& n) const {
  return n_ == n.n_;
}

// Sobrecarga del operador de comparación !=
template <unsigned char Base>
bool BigUnsigned<Base>::operator!=(const BigUnsigned<Base>& n) const {
  return n_ != n.n_;
}

// Sobrecarga del operador de comparación <
template <unsigned char Base>
bool BigUnsigned<Base>::operator<(const BigUnsigned<Base>& n) const {
  std::vector<unsigned char> v1 = n_, v2 = n.n_;
  int size1 = v1.size(), size2 = v2.size();
  if (size1 != size2) return size1 < size2;
  for (int i = size1 - 1; i >= 0; i--) {
    if (v1[i] != v2[i]) return v1[i] < v2[i];
  }
  return false;
}

// Sobrecarga del operador de comparación >
template <unsigned char Base>
bool BigUnsigned<Base>::operator>(const BigUnsigned<Base>& n) const {
  return n < *this;
}

// Sobrecarga del operador de comparación <=
template <unsigned char Base>
bool BigUnsigned<Base>::operator<=(const BigUnsigned<Base>& n) const {
  return !(n < *this);
}

// Sobrecarga del operador de comparación >=
template <unsigned char Base>
bool BigUnsigned<Base>::operator>=(const BigUnsigned<Base>& n) const {
  return !(*this < n);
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

// Sobrecarga del operador de suma
template <unsigned char Base>
BigUnsigned<Base> BigUnsigned<Base>::operator+(const BigUnsigned<Base>& n) const {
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
  return BigUnsigned<Base>(result);
}

// Sobrecarga del operador de resta
template <unsigned char Base>
BigUnsigned<Base> BigUnsigned<Base>::operator-(const BigUnsigned<Base>& n) const {
  if (*this < n) throw std::runtime_error("Error: El sustraendo es menor que el minuendo");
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
  return BigUnsigned<Base>(result);
}

// Sobrecarga del operador de multiplicación
template <unsigned char Base>
BigUnsigned<Base> BigUnsigned<Base>::operator*(const BigUnsigned<Base>& n) const {
  if (is_zero() || n.is_zero()) return BigUnsigned<Base>();
  BigUnsigned<Base> result(0);
  const BigUnsigned<Base>& tmp1 = (*this < n) ? *this : n;
  const BigUnsigned<Base>& tmp2 = (*this < n) ? n : *this;
  for (BigUnsigned<Base> i = 0; i < tmp1; i++) {
    result = result + tmp2;
  }
  return result;
}

// Sobrecarga del operador división
template <unsigned char Base>
BigUnsigned<Base> BigUnsigned<Base>::operator/(const BigUnsigned<Base>& n) const {
  if (n.is_zero()) throw std::runtime_error("Error: División por cero");
  BigUnsigned<Base> result(0), tmp = *this;
  while (tmp >= n) {
    tmp = tmp - n;
    result++;
  }
  return result;
}

// Sobrecarga del operador de módulo
template <unsigned char Base>
BigUnsigned<Base> BigUnsigned<Base>::operator%(const BigUnsigned<Base>& n) const {
  if (n.is_zero()) throw std::runtime_error("Error: División por cero");
  BigUnsigned<Base> result = *this;
  while (result >= n) {
    result = result - n;
  }
  return result;
}

// Sobrecarga del operador de salida
template <unsigned char Base>
std::ostream& operator<<(std::ostream& os, const BigUnsigned<Base>& n) {
  const std::vector<unsigned char>& v = n.n_;
  for (int i = v.size() - 1; i >= 0; i--) {
    if (v[i] < 10) {
      os << (char)(v[i] + '0');
    } else {
      os << (char)(v[i] + 'A' - 10);
    }
  }
  return os;
}

// Sobrecarga del operador de entrada
template <unsigned char Base>
std::istream& operator>>(std::istream& is, BigUnsigned<Base>& n) {
  std::string str;
  is >> str;
  n = BigUnsigned<Base>(str);
  return is;
}

// Comprobar si un número es cero
template <unsigned char Base>
bool BigUnsigned<Base>::is_zero() const {
  return n_.size() == 1 && n_[0] == 0;
}

// Especificación de plantilla para números en binario puro
template <> class BigUnsigned<2> {
 public:
  BigUnsigned(unsigned n = 0);
  BigUnsigned(const std::vector<bool>&);
  BigUnsigned(const std::string&);
  BigUnsigned(const BigUnsigned&);
  BigUnsigned& operator=(const BigUnsigned&);

  bool operator==(const BigUnsigned&) const;
  bool operator!=(const BigUnsigned&) const;
  bool operator<(const BigUnsigned&) const;
  bool operator>(const BigUnsigned&) const;
  bool operator<=(const BigUnsigned&) const;
  bool operator>=(const BigUnsigned&) const;

  BigUnsigned& operator++();
  BigUnsigned operator++(int);
  BigUnsigned& operator--();
  BigUnsigned operator--(int);

  BigUnsigned operator+(const BigUnsigned&) const;
  BigUnsigned operator-(const BigUnsigned&) const;
  BigUnsigned operator*(const BigUnsigned&) const;
  BigUnsigned operator/(const BigUnsigned&) const;
  BigUnsigned operator%(const BigUnsigned&) const;

  friend std::ostream& operator<< <>(std::ostream&, const BigUnsigned<2>&);
  friend std::istream& operator>> <>(std::istream&, BigUnsigned<2>&);

  const std::vector<bool>& get_n() const { return n_; }

  bool is_zero() const;

 private:
  std::vector<bool> n_;
};

// Constructor a partir de números naturales
BigUnsigned<2>::BigUnsigned(unsigned n) {
  if (n == 0) n_.push_back(0);
  while (n > 0) {
    n_.push_back(n % 2);
    n = n / 2;
  }
}

// Constructor a partir de un vector
BigUnsigned<2>::BigUnsigned(const std::vector<bool>& n) : n_{n} {}

// Constructor a partir de una cadena
BigUnsigned<2>::BigUnsigned(const std::string& str) {
  if (str.empty()) throw std::invalid_argument("Error: Cadena vacía");
  n_.reserve(str.length());
  for (int i = str.length() - 1; i >= 0; i--) {
    if (str[i] == '0') {
      n_.push_back(0);
    } else if (str[i] == '1') {
      n_.push_back(1);
    } else {
      throw std::invalid_argument("Error: Entrada no válida");
    }
  }
  while (n_.size() > 1 && n_.back() == 0) {
    n_.pop_back();
  }
}

// Constructor de copia
BigUnsigned<2>::BigUnsigned(const BigUnsigned<2>& n) : n_{n.n_} {}

// Sobrecarga del operador de asignación
BigUnsigned<2>& BigUnsigned<2>::operator=(const BigUnsigned<2>& n) {
  n_ = n.n_;
  return *this;
}

// Sobrecarga del operador de comparación ==
bool BigUnsigned<2>::operator==(const BigUnsigned<2>& n) const {
  return n_ == n.n_;
}

// Sobrecarga del operador de comparación !=
bool BigUnsigned<2>::operator!=(const BigUnsigned<2>& n) const {
  return n_ != n.n_;
}

// Sobrecarga del operador de comparación <
bool BigUnsigned<2>::operator<(const BigUnsigned<2>& n) const {
  std::vector<bool> v1 = n_, v2 = n.n_;
  int size1 = v1.size(), size2 = v2.size();
  if (size1 != size2) return size1 < size2;
  for (int i = size1 - 1; i >= 0; i--) {
    if (v1[i] != v2[i]) return v1[i] < v2[i];
  }
  return false;
}

// Sobrecarga del operador de comparación >
bool BigUnsigned<2>::operator>(const BigUnsigned<2>& n) const {
  return n < *this;
}

// Sobrecarga del operador de comparación <=
bool BigUnsigned<2>::operator<=(const BigUnsigned<2>& n) const {
  return !(n < *this);
}

// Sobrecarga del operador de comparación >=
bool BigUnsigned<2>::operator>=(const BigUnsigned<2>& n) const {
  return !(*this < n);
}

// Sobrecarga del operador de pre-incremento
BigUnsigned<2>& BigUnsigned<2>::operator++() {
  *this = *this + BigUnsigned<2>(1);
  return *this;
}

// Sobrecarga del operador de post-incremento
BigUnsigned<2> BigUnsigned<2>::operator++(int) {
  BigUnsigned<2> tmp = *this;
  *this = *this + BigUnsigned<2>(1);
  return tmp;
}

// Sobrecarga del operador de pre-decremento
BigUnsigned<2>& BigUnsigned<2>::operator--() {
  if (*this > BigUnsigned<2>(0)) *this = *this - BigUnsigned<2>(1);
  return *this;
}

// Sobrecarga del operador de post-decremento
BigUnsigned<2> BigUnsigned<2>::operator--(int) {
  if (*this == BigUnsigned<2>(0)) return *this;
  BigUnsigned<2> tmp = *this;
  *this = *this - BigUnsigned<2>(1);
  return tmp;
}

// Sobrecarga del operador de suma
BigUnsigned<2> BigUnsigned<2>::operator+(const BigUnsigned<2>& n) const {
  const std::vector<bool>& v1 = n_, v2 = n.n_;
  int size1 = v1.size(), size2 = v2.size();
  int max_size = (size1 > size2) ? size1 : size2;
  std::vector<bool> result;
  result.reserve(max_size + 1);
  bool carry = 0;
  for (int i = 0; i < max_size; i++) {
    bool tmp1 = (i < size1) ? v1[i] : 0;
    bool tmp2 = (i < size2) ? v2[i] : 0;
    result.push_back(tmp1 ^ tmp2 ^ carry);
    carry = (tmp1 && tmp2) || (carry && (tmp1 || tmp2));
  }
  if (carry) result.push_back(carry);
  return BigUnsigned<2>(result);
}

// Sobrecarga del operador de resta
BigUnsigned<2> BigUnsigned<2>::operator-(const BigUnsigned<2>& n) const {
  if (*this < n) throw std::runtime_error("Error: El sustraendo es menor que el minuendo");
  const std::vector<bool>& v1 = n_, v2 = n.n_;
  int size1 = v1.size(), size2 = v2.size();
  std::vector<bool> result;
  result.reserve(size1);
  bool borrow = 0;
  for (int i = 0; i < size1; i++) {
    bool tmp1 = v1[i];
    bool tmp2 = (i < size2) ? v2[i] : 0;
    result.push_back(tmp1 ^ tmp2 ^ borrow);
    borrow = (!tmp1 && tmp2) || (!tmp1 && borrow) || (tmp2 && borrow);
  }
  while (result.size() > 1 && result.back() == 0) {
    result.pop_back();
  }
  return BigUnsigned<2>(result);
}

// Sobrecarga del operador de multiplicación
BigUnsigned<2> BigUnsigned<2>::operator*(const BigUnsigned<2>& n) const {
  if (is_zero() || n.is_zero()) return BigUnsigned<2>();
  BigUnsigned<2> result(0);
  const BigUnsigned<2>& tmp1 = (*this < n) ? *this : n;
  const BigUnsigned<2>& tmp2 = (*this < n) ? n : *this;
  for (BigUnsigned<2> i = 0; i < tmp1; i++) {
    result = result + tmp2;
  }
  return result;
}

// Sobrecarga del operador división
BigUnsigned<2> BigUnsigned<2>::operator/(const BigUnsigned<2>& n) const {
  if (n.is_zero()) throw std::runtime_error("Error: División por cero");
  BigUnsigned<2> result(0), tmp = *this;
  while (tmp >= n) {
    tmp = tmp - n;
    result++;
  }
  return result;
}

// Sobrecarga del operador de módulo
BigUnsigned<2> BigUnsigned<2>::operator%(const BigUnsigned<2>& n) const {
  if (n.is_zero()) throw std::runtime_error("Error: División por cero");
  BigUnsigned<2> result = *this;
  while (result >= n) {
    result = result - n;
  }
  return result;
}

// Sobrecarga del operador de salida
template <> std::ostream& operator<<(std::ostream& os, const BigUnsigned<2>& n) {
  const std::vector<bool>& v = n.n_;
  for (int i = v.size() - 1; i >= 0; i--) {
    os << v[i];
  }
  return os;
}

// Sobrecarga del operador de entrada
template <> std::istream& operator>>(std::istream& is, BigUnsigned<2>& n) {
  std::string str;
  is >> str;
  n = BigUnsigned<2>(str);
  return is;
}

// Comprobar si un número es cero
bool BigUnsigned<2>::is_zero() const {
  return n_.size() == 1 && !n_[0];
}
