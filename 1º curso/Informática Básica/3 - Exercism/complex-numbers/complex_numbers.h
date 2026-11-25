#if !defined(COMPLEX_NUMBERS_H)
#define COMPLEX_NUMBERS_H

namespace complex_numbers {
  class Complex {
   public:
    Complex(double real, double imag) : real_(real), imag_(imag) {}
    double real() const { return real_; }
    double imag() const { return imag_; }
    double abs() const;
    Complex conj() const;
    Complex exp() const;
   private:
    double real_;
    double imag_;
  };

  Complex operator+(const Complex& first_number, const Complex& second_number);
  Complex operator-(const Complex& first_number, const Complex& second_number);
  Complex operator*(const Complex& first_number, const Complex& second_number);
  Complex operator/(const Complex& first_number, const Complex& second_number);
}  // namespace complex_numbers

#endif  // COMPLEX_NUMBERS_H
