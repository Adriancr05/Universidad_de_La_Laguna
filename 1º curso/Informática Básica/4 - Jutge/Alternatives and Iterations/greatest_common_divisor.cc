#include <iostream>

int main() {
  long x, y, a, b, gcd;
  std::cin >> x >> y;
  if (x > y) {
    a = x;
    b = y;
  }
  else if (x < y) {
    a = y;
    b = x;
  }
  else {
    std::cout << "The gcd of " << x << " and " << y << " is " << x << "." << std::endl;
  }
  if (a % b == 0) {
    std::cout << "The gcd of " << x << " and " << y << " is " << b << "." << std::endl;
  }
  else {
    long r = a % b;
    while (r != 0) {
      gcd = r;
      r = b % r;
      b = gcd;
    }
    std::cout << "The gcd of " << x << " and " << y << " is " << gcd << "." << std::endl;
  }
  return 0;
}
