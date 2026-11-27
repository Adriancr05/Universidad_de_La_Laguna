#include "BigUnsigned.h"

// Constructor a partir de números naturales
BigUnsigned::BigUnsigned(unsigned n) {
  if (n == 0) n_.push_back(n);
  while (n > 0) {
    n_.push_back(n % 10);
    n = n / 10;
  }
}

// Constructor a partir de un vector
BigUnsigned::BigUnsigned(const std::vector<unsigned char>& n) : n_{n} {}

BigUnsigned::BigUnsigned(const std::string& str) {
  if (str.empty()) throw std::invalid_argument("Error: Cadena vacía");
  n_.reserve(str.length());
  for (int i = str.length() - 1; i >= 0; i--) {
    if (!isdigit(str[i])) throw std::invalid_argument("Error: Entrada no válida");
    n_.push_back(str[i] - '0');
  }
  while (n_.size() > 1 && n_.back() == 0) {
    n_.pop_back();
  }
}

// Constructor de copia
BigUnsigned::BigUnsigned(const BigUnsigned& n) {
  n_ = n.n_;
}

// Sobrecarga del operador de asignación
BigUnsigned& BigUnsigned::operator=(const BigUnsigned& n) {
  n_ = n.n_;
  return *this;
}

// Sobrecarga del operador de comparación ==
bool BigUnsigned::operator==(const BigUnsigned& n) const {
  return n_ == n.n_;
}

// Sobrecarga del operador de pre-incremento
BigUnsigned& BigUnsigned::operator++() {
  *this = *this + BigUnsigned(1);
  return *this;
}

// Sobrecarga del operador de post-incremento
BigUnsigned BigUnsigned::operator++(int) {
  BigUnsigned tmp = *this;
  *this = *this + BigUnsigned(1);
  return tmp;
}

// Sobrecarga del operador de pre-decremento
BigUnsigned& BigUnsigned::operator--() {
  if (*this > BigUnsigned(0)) *this = *this - BigUnsigned(1);
  return *this;
}

// Sobrecarga del operador de post-decremento
BigUnsigned BigUnsigned::operator--(int) {
  if (*this == BigUnsigned(0)) return *this;
  BigUnsigned tmp = *this;
  *this = *this - BigUnsigned(1);
  return tmp;
}

// Comprobar si un número es cero
bool BigUnsigned::is_zero() const {
  return n_.size() == 1 && n_[0] == 0;
}

// Sobrecarga del operador de salida
std::ostream& operator<<(std::ostream& os, const BigUnsigned& n) {
  std::vector<unsigned char> v = n.get_n();
  for (int i = v.size() - 1; i >= 0; i--) {
    os << (char)(v[i] + '0');
  }
  return os;
}

// Sobrecarga del operador de entrada
std::istream& operator>>(std::istream& is, BigUnsigned& n) {
  std::string str;
  is >> str;
  n = BigUnsigned(str);
  return is;
}

// Sobrecarga del operador de comparación <
bool operator<(const BigUnsigned& n1, const BigUnsigned& n2) {
  std::vector<unsigned char> v1 = n1.get_n(), v2 = n2.get_n();
  int size1 = v1.size(), size2 = v2.size();
  if (size1 != size2) return size1 < size2;
  for (int i = size1 - 1; i >= 0; i--) {
    if (v1[i] != v2[i]) return v1[i] < v2[i];
  }
  return false;
}

// Sobrecarga del operador de comparación >
bool operator>(const BigUnsigned& n1, const BigUnsigned& n2) {
  if (n1 == n2) return false;
  return !(n1 < n2);
}

// Sobrecarga del operador de comparación <=
bool operator<=(const BigUnsigned& n1, const BigUnsigned& n2) {
  return (n1 < n2) || (n1 == n2);
}

// Sobrecarga del operador de comparación >=
bool operator>=(const BigUnsigned& n1, const BigUnsigned& n2) {
  return (n1 > n2) || (n1 == n2);
}

// Sobrecarga del operador de suma
BigUnsigned operator+(const BigUnsigned& n1, const BigUnsigned& n2) {
  const std::vector<unsigned char>& v1 = n1.get_n(), v2 = n2.get_n();
  int size1 = v1.size(), size2 = v2.size();
  int max_size = (size1 > size2) ? size1 : size2;
  std::vector<unsigned char> result;
  result.reserve(max_size + 1);
  unsigned char carry = 0;
  for (int i = 0; i < max_size; i++) {
    unsigned char tmp1 = (i < size1) ? v1[i] : 0;
    unsigned char tmp2 = (i < size2) ? v2[i] : 0;
    unsigned char sum = tmp1 + tmp2 + carry;
    carry = sum / 10;
    result.push_back(sum % 10);
  }
  if (carry > 0) result.push_back(carry);
  return BigUnsigned(result);
}

// Sobrecarga del operador de resta
BigUnsigned operator-(const BigUnsigned& n1, const BigUnsigned& n2) {
  if (n1 < n2) throw std::runtime_error("Error: El subtraendo es menor que el minuendo");
  const std::vector<unsigned char>& v1 = n1.get_n(), v2 = n2.get_n();
  int size1 = v1.size(), size2 = v2.size();
  std::vector<unsigned char> result;
  result.reserve(size1);
  unsigned char borrow = 0;
  for (int i = 0; i < size1; i++) {
    unsigned char tmp1 = v1[i], tmp2 = (i < size2) ? v2[i] : 0;
    if (tmp1 < tmp2 + borrow) {
      result.push_back(10 + tmp1 - tmp2 - borrow);
      borrow = 1;
    } else {
      result.push_back(tmp1 - tmp2 - borrow);
      borrow = 0;
    }
  }
  while (result.size() > 1 && result.back() == 0) {
    result.pop_back();
  }
  return BigUnsigned(result);
}

// Sobrecarga del operador de multiplicación
BigUnsigned operator*(const BigUnsigned& n1, const BigUnsigned& n2) {
  if (n1.is_zero() || n2.is_zero()) return BigUnsigned();
  BigUnsigned result = 0;
  const BigUnsigned& tmp1 = (n1 < n2) ? n1 : n2;
  const BigUnsigned& tmp2 = (n1 < n2) ? n2 : n1;
  for (BigUnsigned i = 0; i < tmp1; i++) {
    result = result + tmp2;
  }
  return result;
}

// Sobrecarga del operador división
BigUnsigned operator/(const BigUnsigned& n1, const BigUnsigned& n2) {
  if (n2.is_zero()) throw std::runtime_error("Error: División por cero");
  BigUnsigned result = 0, tmp = n1;
  while (tmp >= n2) {
    tmp = tmp - n2;
    result++;
  }
  return result;
}

// Sobrecarga del operador de módulo
BigUnsigned operator%(const BigUnsigned& n1, const BigUnsigned& n2) {
  if (n2.is_zero()) throw std::runtime_error("Error: División por cero");
  BigUnsigned result = n1, tmp = 0;
  while (result >= n2) {
    result = result - n2;
    tmp++;
  }
  return result;
}
