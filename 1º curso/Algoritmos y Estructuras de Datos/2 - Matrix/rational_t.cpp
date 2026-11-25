// AUTOR: Adrián Castro Rodríguez
// FECHA: 27 feb 2024
// EMAIL: alu0101649931@ull.edu.es
// VERSION: 1.0
// ASIGNATURA: Algoritmos y Estructuras de Datos
// PRÁCTICA Nº: 2

#include "rational_t.hpp"

rational_t::rational_t(const int n, const int d) {
  assert(d != 0);
  num_ = n, den_ = d;
}

inline int rational_t::get_num() const {
  return num_;
}

inline int rational_t::get_den() const {
  return den_;
}

void rational_t::set_num(const int n) {
  num_ = n;
}

void rational_t::set_den(const int d) {
  assert(d != 0);
  den_ = d;
}

inline double rational_t::value() const { 
  return double(get_num()) / get_den();
}

rational_t  rational_t::opposite() const { 
  return rational_t((-1) * get_num(), get_den());
}

rational_t rational_t::reciprocal() const { 
  return rational_t(get_den(), get_num());
}

bool rational_t::is_equal(const rational_t& r, const double precision) const { 
  return fabs(value() - r.value()) < precision;
}

bool rational_t::is_greater(const rational_t& r, const double precision) const {
  return (value() - r.value()) > precision;
}

bool rational_t::is_less(const rational_t& r, const double precision) const {
  return r.is_greater(*this, precision);
}

rational_t rational_t::add(const rational_t& r) const {
  return rational_t(get_num() * r.get_den() + get_den() * r.get_num(), 
                    get_den() * r.get_den());
}

rational_t rational_t::substract(const rational_t& r) const {
  return add(r.opposite());
}

rational_t rational_t::multiply(const rational_t& r) const {
  return rational_t(get_num() * r.get_num(), get_den() * r.get_den());
}

rational_t rational_t::divide(const rational_t& r) const {
  return multiply(r.reciprocal());
}

rational_t operator+(const rational_t& a, const rational_t& b) {
  return a.add(b);
}

rational_t operator-(const rational_t& a, const rational_t& b) {
  return a.substract(b);
}

rational_t operator*(const rational_t& a, const rational_t& b) {
  return a.multiply(b);
}

rational_t operator/(const rational_t& a, const rational_t& b){
  return a.divide(b);
}

void rational_t::write(ostream& os) const {
  os << get_num() << "/" << get_den() << "=" << value() << endl;
}

void rational_t::read(istream& is) {
  is >> num_ >> den_;
  assert(den_ != 0);
}

ostream& operator<<(ostream& os, const rational_t& r) {
  r.write(os);
  return os;
}

istream& operator>>(istream& is, rational_t& r) {
  r.read(is);
  return is;
}