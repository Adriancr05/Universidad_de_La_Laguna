#include <iostream>

int main() {
  int x, y, z, w;
  std::cin >> x >> y;
  if (x >= y) {
    z = x;
    w = y;
  }
  else {
    z = y;
    w = x;
  }
  for (int i = z; i >= w; i--) {
    std::cout << i << std::endl;
  }
  return 0;
}
