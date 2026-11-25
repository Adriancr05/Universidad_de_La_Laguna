#include <iostream>

int main() {
  int n;
  while (std::cin >> n) {
    std::cout << n / 100 - 1 << std::endl;
  }
  return 0;
}
