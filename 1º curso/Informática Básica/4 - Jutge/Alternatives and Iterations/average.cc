#include <iostream>
#include <vector>
#include <iomanip>

int main() {
  double n, sum = 0, average;
  std::vector<double> v;
  while (std::cin >> n) {
    v.emplace_back(n);
  }
  for (int i = 0; i < v.size(); i++) {
    sum += v[i];
  }
  average = sum / v.size();
  std::cout << std::fixed << std::setprecision(2) << average << std::endl;
  return 0;
}
