#include <iostream>
#include <string>

int main() {
  std::string n;
  while (std::cin >> n) {
    int sum {0};
    for (const auto& i : n) {
      std::string number;
      number.push_back(i);
      sum += std::stoi(number);
    }
    std::cout << "The sum of the digits of " << n << " is " << sum << "." << std::endl;
  }
  return 0;
}
