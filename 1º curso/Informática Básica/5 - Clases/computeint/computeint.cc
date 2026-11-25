#include <cmath>
#include <vector>

#include "computeint.h"

int ComputeInt::Factorial() const {
  int factorial {1};
  for (int i {number_}; i > 1; i--) {
    factorial *= i;
  }
  return factorial;
}

int ComputeInt::SumSerie() const {
  int sum {0};
  for (int i {1}; i <= number_; i++) {
    sum += i;
  }
  return sum;
}

bool ComputeInt::IsPrime() const {
  if (number_ <= 1) {
    return false;
  }
  for (int i {2}; i <= sqrt(number_); i++) {
    if (number_ % i == 0) {
      return false;
    }
  }
  return true;
}

std::vector<int> ComputeInt::SplitDigits() const {
  int number {number_};
  std::vector<int> digits;
  while (number != 0) {
    digits.push_back(number % 10);
    number /= 10;
  }
  return digits;
}

bool ComputeInt::IsPerfectPrime() {
  int number {number_};
  while (true) {
    if (!IsPrime()) {
      number_ = number;
      return false;
    }
    if (number_ < 10) {
      number_ = number;
      return IsPrime();
    }
    std::vector<int> digits {SplitDigits()};
    int sum {0};
    for (const auto& digit : digits) {
      sum += digit;
    }
    number_ = sum;
  }
}

int ComputeInt::GreatestCommonDivisor(int number) const {
  int numerator, divider, greatest_common_divisor;
  if (number_ > number) {
    numerator = number_;
    divider = number;
  } else if (number_ < number) {
    numerator = number;
    divider = number_;
  } else {
    return number_;
  }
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


bool ComputeInt::AreRelativePrimes(int number) const {
  return GreatestCommonDivisor(number) == 1;
}
