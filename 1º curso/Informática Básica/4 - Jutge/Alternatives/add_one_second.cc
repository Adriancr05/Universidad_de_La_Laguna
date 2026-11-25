#include <iostream>
#include <string>

int main() {
  int h, m, s;
  std::string hh, mm, ss;
  std::cin >> h >> m >> s;
  s++;
  if (s == 60) {
    s = 0;
    m++;
  }
  if (m == 60) {
    m = 0;
    h++;
  }
  if (h == 24) {
    h = 0;
  }
  if (h < 10) {
    hh = "0" + std::to_string(h);
  }
  else {
    hh = std::to_string(h);
  }
  if (m < 10) {
    mm = "0" + std::to_string(m);
  }
  else {
    mm = std::to_string(m);
  }
  if (s < 10) {
    ss = "0" + std::to_string(s);
  }
  else {
    ss = std::to_string(s);
  }
  std::cout << hh << ":" << mm << ":" << ss << std::endl;
  return 0;
}
