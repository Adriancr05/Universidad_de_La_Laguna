#include <iostream>
#include <cmath>

int main() {
  long long n;
  std::cin >> n;
  std::cout << 0;
  for (long long i = 1; i <= n; i++) {
    long long j = pow(i, 3);
    std::cout << "," << j;
  }
  std::cout << std::endl;
  return 0;
}
