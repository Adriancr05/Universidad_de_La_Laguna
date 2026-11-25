#include <iostream>

int main() {
  int n;
  std::cin >> n;
  for (int i {1}, j {n - 1}; i < 2 * n; i += 2, j--) {
    for (int z {0}; z < j; z++) {
      std::cout << " ";
    }
    for (int z {0}; z < i; z++) {
      std::cout << "*";
    }
    std::cout << std::endl;
  }
  for (int i {2 * n - 3}, j {1}; i > 0; i -= 2, j++) {
    for (int z {0}; z < j; z++) {
      std::cout << " ";
    }
    for (int z {0}; z < i; z++) {
      std::cout << "*";
    }
    std::cout << std::endl;
  }
  return 0;
}
