#include <cmath>

#include "complex_numbers.h"

namespace complex_numbers {
  Complex Complex::conj() const {
    return Complex(real_, -imag_);
  }
  
  double Complex::abs() const {
    return sqrt(real_ * real_ + imag_ * imag_);
  }

  Complex Complex::exp() const {
    return Complex(std::exp(real_) * cos(imag_), std::exp(real_) *
                   sin(imag_));
  }

  Complex operator+(const Complex& first_number, const Complex& second_number) {
    return Complex(first_number.real() + second_number.real(),
                   first_number.imag() + second_number.imag());
  }

  Complex operator-(const Complex& first_number, const Complex& second_number) {
    return Complex(first_number.real() - second_number.real(),
                   first_number.imag() - second_number.imag());
  }

  Complex operator*(const Complex& first_number, const Complex& second_number) {
    return Complex(first_number.real() * second_number.real() -
                   first_number.imag() * second_number.imag(),
                   first_number.real() * second_number.imag() +
                   first_number.imag() * second_number.real());
  }

  Complex operator/(const Complex& first_number, const Complex& second_number) {
    double denominator {second_number.real() * second_number.real() +
                        second_number.imag() * second_number.imag()};
    return Complex((first_number.real() * second_number.real() +
                  first_number.imag() * second_number.imag()) / denominator,
                  (first_number.imag() * second_number.real() -
                  first_number.real() * second_number.imag()) / denominator);
  }
}  // namespace complex_numbers
