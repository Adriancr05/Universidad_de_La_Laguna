#include <iostream>

int main() {
  int k, x, b, c, q, p, y, z, n, e, Y;
  while (std::cin >> Y) {
    k = Y / 100;
    x = Y % 19;
    b = Y % 4;
    c = Y % 7;
    q = k / 4;
    p = (13 + 8 * k) / 25;
    y = (15 - p + k - q) % 30;
    z = (19 * x + y) % 30;
    n = (4 + k - q) % 7;
    e = (2 * b + 4 * c + 6 * z + n) % 7;
    if (z + e <= 9) {
      std::cout << 22 + z + e << "/3" << std::endl;
    } else if (z == 29 && e == 6) {
      std::cout << "19/4" << std::endl;
    } else if (z == 28 && e == 6 && x > 10) {
      std::cout << "18/4" << std::endl;
    } else {
      std::cout << z + e - 9 << "/4" << std::endl;
    }
  }
  return 0;
}
