#include <iostream>
#include <cmath>

int main() {
  int n, sum = 0;
  std::cin >> n;
  for (int i = 1; i <= n; i++) {
    sum += pow(i, 2);
  }
  std::cout << sum << std::endl;
  return 0;
}
