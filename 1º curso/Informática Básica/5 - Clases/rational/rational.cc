#include <fstream>
#include <string>

#include "rational.h"

Rational::Rational(const int numerator, const int divider) {
  if (divider != 0) {
    numerator_ = numerator;
    divider_ = divider;
    SimplifyFraction();
  }
}

std::ostream& operator<<(std::ostream& out, const Rational& rational) {
  return (rational.divider() == 1) ? out << rational.numerator() :
                                     out << rational.numerator() << "/"
                                         << rational.divider();
}

std::istream& operator>>(std::istream& in, Rational& rational) {
  int numerator, divider;
  char slash;
  in >> numerator >> slash >> divider;
  rational = Rational(numerator, divider);
  return in;
}

Rational operator+(const Rational& first_number, const Rational& second_number) {
  Rational rational (first_number.numerator() * second_number.divider() +
                     second_number.numerator() * first_number.divider(),
                     first_number.divider() * second_number.divider());
  rational.SimplifyFraction();
  return rational;
}

Rational operator-(const Rational& first_number, const Rational& second_number) {
  Rational rational (first_number.numerator() * second_number.divider() -
                     second_number.numerator() * first_number.divider(),
                     first_number.divider() * second_number.divider());
  rational.SimplifyFraction();
  return rational;
}

Rational operator*(const Rational& first_number, const Rational& second_number) {
  Rational rational (first_number.numerator() * second_number.numerator(),
                     first_number.divider() * second_number.divider());
  rational.SimplifyFraction();
  return rational;
}

Rational operator/(const Rational& first_number, const Rational& second_number) {
  Rational rational (first_number.numerator() * second_number.divider(),
                     first_number.divider() * second_number.numerator());
  rational.SimplifyFraction();
  return rational;
}

int Rational::GreatestCommonDivisor() const {
  int numerator {abs(numerator_)};
  int divider {abs(divider_)};
  int greatest_common_divisor;
  if (numerator % divider == 0) {
    return divider;
  } else {
    int remainder = numerator % divider;
    while (remainder != 0) {
      greatest_common_divisor = remainder;
      remainder = divider % remainder;
      divider = greatest_common_divisor;
    }
    return greatest_common_divisor;
  }
}

void Rational::SimplifyFraction() {
  int greatest_common_divisor {GreatestCommonDivisor()};
  numerator_ /= greatest_common_divisor;
  divider_ /= greatest_common_divisor;
  if (divider_ < 0) {
    numerator_ = -numerator_;
    divider_ = -divider_;
  }
}
