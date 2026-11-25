#include <iostream>
#include <vector>

int main() {
  int n;
  std::cin >> n;
  for (int i = 0; i < n; i++) {
    int x;
    std::vector<int> v;
    while (x != 0) {
      std::cin >> x;
      v.emplace_back(x);
    }
    int z = 0;
    for (int i = 0; i < v.size() - 1; i++) {
      if (v[i + 1] > v[i]) {
        z++;
      }
    }
    std::cout << z << std::endl;
  }
  return 0;
}
