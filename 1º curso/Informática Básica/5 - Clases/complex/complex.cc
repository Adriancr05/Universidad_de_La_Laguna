#include <iostream>
#include <cmath>

#include "complex.h"

double Complex::AbsoluteValue() const {
  return sqrt(real_ * real_ + imaginary_ * imaginary_);
}

Complex Complex::Conjugate() const {
  return Complex(real_, -imaginary_);
}

Complex Complex::Exponent() const {
  return Complex(std::exp(real_) * cos(imaginary_), std::exp(real_) *
                 sin(imaginary_));
}

Complex operator+(const Complex& first_number, const Complex& second_number) {
  return Complex(first_number.real() + second_number.real(),
                 first_number.imaginary() + second_number.imaginary());
}

Complex operator-(const Complex& first_number, const Complex& second_number) {
  return Complex(first_number.real() - second_number.real(),
                 first_number.imaginary() - second_number.imaginary());
}

Complex operator*(const Complex& first_number, const Complex& second_number) {
  return Complex(first_number.real() * second_number.real() -
                 first_number.imaginary() * second_number.imaginary(),
                 first_number.real() * second_number.imaginary() +
                 first_number.imaginary() * second_number.real());
}

Complex operator/(const Complex& first_number, const Complex& second_number) {
  double denominator {second_number.real() * second_number.real() +
                      second_number.imaginary() * second_number.imaginary()};
  return Complex((first_number.real() * second_number.real() +
                 first_number.imaginary() * second_number.imaginary()) /
                 denominator, (first_number.imaginary() * second_number.real() -
                 first_number.real() * second_number.imaginary()) /
                 denominator);
}

std::ostream& operator<<(std::ostream& out, const Complex& complex) {
  return (complex.imaginary() > 0) ? out << complex.real() << " + "
                                         << complex.imaginary() << "i" :
                                     out << complex.real() << " - "
                                         << -complex.imaginary() << "i";
}
