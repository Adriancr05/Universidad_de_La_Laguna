#include <iostream>
#include <string>

int main() {
  int n;
  std::cin >> n;
  if (n != 0) {
    for (int i = n; i >= 2; i /= 2) {
      std::cout << std::to_string(i % 2);
    }
    std::cout << "1" << std::endl;
  }
  else {
    std::cout << "0" << std::endl;
  }
  return 0;
}
