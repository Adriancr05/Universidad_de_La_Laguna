#ifndef RATIONAL_H
#define RATIONAL_H

class Rational {
 public:
  Rational() : numerator_(0), divider_(1) {}
  Rational(const int numerator, const int divider);
  int numerator() const { return numerator_; }
  int divider() const { return divider_; }
  void SimplifyFraction();
  friend std::ostream& operator<<(std::ostream& out, const Rational& rational);
  friend std::istream& operator>>(std::istream& in, Rational& rational);
 private:
  int numerator_;
  int divider_;
  int GreatestCommonDivisor() const;
};


Rational operator+(const Rational& first_number, const Rational& second_number);
Rational operator-(const Rational& first_number, const Rational& second_number);
Rational operator*(const Rational& first_number, const Rational& second_number);
Rational operator/(const Rational& first_number, const Rational& second_number);

#endif
