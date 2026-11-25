#include <iostream>
#include <cmath>

int main() {
  int a, b;
  while (std::cin >> a >> b) {
    std::cout << static_cast<long int>(pow(a, b)) << std::endl;
  }
  return 0;
}
