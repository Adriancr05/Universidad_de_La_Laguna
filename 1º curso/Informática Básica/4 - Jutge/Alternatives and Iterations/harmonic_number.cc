#include <iostream>
#include <cmath>
#include <iomanip>

int main() {
  double n, h = 0;
  std::cin >> n;
  for (int i = 1; i <= n; i++) {
    h = h + (1.0 / i);
  }
  std::cout << std::fixed << std::setprecision(4) << h << std::endl;
  return 0;
}
