#include <iostream>

int main() {
  int a, b;
  std::cin >> a >> b;
  if (a <= b) {
    std::cout << a;
    for (int i = a; i < b; i++) {
      std::cout << "," << i + 1;
    }
    std::cout << std::endl;
  }
  else {
    std::cout << std::endl;
  }
  return 0;
}
