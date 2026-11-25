#ifndef COMPLEX_H
#define COMPLEX_H

class Complex {
 public:
  Complex() : real_(0.0), imaginary_(0.0) {}
  Complex(const double real, const double imaginary) : real_(real),
                                                       imaginary_(imaginary) {}
  double real() const { return real_; }
  double imaginary() const { return imaginary_; }
  double AbsoluteValue() const;
  Complex Conjugate() const;
  Complex Exponent() const;
  friend std::ostream& operator<<(std::ostream& out, const Complex& complex);
 private:
  double real_;
  double imaginary_;
};

Complex operator+(const Complex& first_number, const Complex& second_number);
Complex operator-(const Complex& first_number, const Complex& second_number);
Complex operator*(const Complex& first_number, const Complex& second_number);
Complex operator/(const Complex& first_number, const Complex& second_number);

#endif
