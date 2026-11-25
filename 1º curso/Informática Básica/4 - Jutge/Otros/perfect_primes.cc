#include <cmath>
#include <vector>

bool IsPrime(int n) {
  if (n <= 1) {
    return false;
  }
  for (int i {2}; i <= sqrt(n); i++) {
    if (n % i == 0) {
      return false;
    }
  }
  return true;
}

std::vector<int> SplitDigits(int n) {
  std::vector<int> digits;
  while (n != 0) {
    digits.push_back(n % 10);
    n /= 10;
  }
  return digits;
}

bool is_perfect_prime(int n) {
  while (true) {
    if (!IsPrime(n)) {
      return false;
    }
    if (n < 10) {
      return IsPrime(n);
    }
    std::vector<int> digits {SplitDigits(n)};
    int sum {0};
    for (const auto& number : digits) {
      sum += number;
    }
    n = sum;
  }
}
