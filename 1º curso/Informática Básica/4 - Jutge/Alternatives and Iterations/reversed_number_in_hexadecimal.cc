#include <iostream>
#include <string>

int main() {
  int n;
  std::cin >> n;
  for (int i = n; i >= 16; i /= 16) {
    if (i % 16 <= 9) {
      std::cout << std::to_string(i % 16);
    }
    else if (i % 16 == 10) {
      std::cout << "A";
    }
    else if (i % 16 == 11) {
      std::cout << "B";
    }
    else if (i % 16 == 12) {
      std::cout << "C";
    }
    else if (i % 16 == 13) {
      std::cout << "D";
    }
    else if (i % 16 == 14) {
      std::cout << "E";
    }
    else {
      std::cout << "F";
    }
  }
  while (n >= 16) {
    n /= 16;
  }
  if (n <= 9) {
    std::cout << std::to_string(n) << std::endl;
  }
  else if (n == 10) {
    std::cout << "A" << std::endl;
  }
  else if (n == 11) {
    std::cout << "B" << std::endl;
  }
  else if (n == 12) {
    std::cout << "C" << std::endl;
  }
  else if (n == 13) {
    std::cout << "D" << std::endl;
  }
  else if (n == 14) {
    std::cout << "E" << std::endl;
  }
  else {
    std::cout << "F" << std::endl;
  }
  return 0;
}
