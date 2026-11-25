#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>

int main() {
  double a, x, z = 0;
  std::vector<double> v;
  std::cin >> a;
  while (std::cin >> x) {
    v.emplace_back(x);
  }
  for (int i = 0; i < v.size(); i++) {
    z += (v[i] * pow(a, i));
  }
  std::cout << std::fixed << std::setprecision(4) << z << std::endl;
  return 0;
}
