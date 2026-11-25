#include <iostream>
#include <cmath>

int main() {
  double x;
  std::cin >> x;
  long r = round(x);
  if (static_cast<long>(x) == x) {
    std::cout << static_cast<long>(x) << " " << static_cast<long>(x) << " " << static_cast<long>(x) << std::endl;
  }
  else {
    std::cout << static_cast<long>(x) << " " << static_cast<long>(x + 1) << " " << r << std::endl;
  }
  return 0;
}
