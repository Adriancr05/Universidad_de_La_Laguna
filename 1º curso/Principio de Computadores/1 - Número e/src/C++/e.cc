#include <iostream>
#include <cmath>

const double e = exp(1);

int factorial(int n) {
  int factorial = 1;
  for (int i = 2; i <= n; i++) {
    factorial *= i;
  }
  return factorial;
}

int main() {
  double solution = 0.0, error = 0.00001;
  for (int i = 0; fabs(e - solution) > error; i++) {
    solution += (1.0 / factorial(i));
  }
  std::cout << solution << std::endl;
  std::cout << e << std::endl;
  return 0;
}
