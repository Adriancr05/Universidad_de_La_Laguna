#include <iostream>
#include <string>

int main() {
  std::string n;
  std::cin >> n;
  for (int i = n.size() - 1; i >= 0; i--) {
    std::cout << n[i];
  }
  std::cout << std::endl;
  return 0;
}
