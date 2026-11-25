#include <iostream>
#include <vector>
#include <iomanip>

int main() {
  double a, x;
  std::vector<double> v;
  std::cin >> a;
  while (std::cin >> x) {
    v.push_back(x);
  }
  double z = v[0];
  for (int i = 1; i < v.size(); i++) {
    z = a * z + v[i];
  }
  std::cout << std::fixed << std::setprecision(4) << z << std::endl;
  return 0;
}
