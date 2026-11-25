#include <iostream>
#include <string>
#include <cmath>
#include <iomanip>

int main() {
  int n;
  std::cin >> n;
  for (int i = 0; i < n; i++) {
    double area;
    std::string figure;
    std::cin >> figure;
    if (figure == "rectangle") {
      double x, y;
      std::cin >> x >> y;
      area = x * y;
    }
    else if (figure == "circle") {
      double r;
      const double pi = 3.1415926535897932384626433832795028841971693993751058209749445923078164062862089986280348253421170679;
      std::cin >> r;
      area = pi * pow(r, 2);
    }
    std::cout << std::fixed << std::setprecision(6) << area << std::endl;
  }
  return 0;
}
