#include <iostream>
#include <cmath>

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

int main() {
  int z;
  std::cin >> z;
  for (int i {0}; i < z; i++) {
    long int n;
    std::cin >> n;
    if (IsPrime(n)) {
      std::cout << n << " is prime" << std::endl;
    } else {
      std::cout << n << " is not prime" << std::endl;
    }
  }
}
