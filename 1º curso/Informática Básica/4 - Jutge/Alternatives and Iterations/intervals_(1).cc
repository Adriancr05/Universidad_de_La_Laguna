#include <iostream>

int main() {
  int a, b, c, d, interval_start, interval_end;
  std::cin >> a >> b >> c >> d;
  interval_start = a > c ? a : c;
  interval_end = b < d ? b : d;
  if (interval_end >= interval_start) {
    std::cout << "[" << interval_start << "," << interval_end << "]" << std::endl;
  } else {
    std::cout << "[]" << std::endl;
  }
  return 0;
}
