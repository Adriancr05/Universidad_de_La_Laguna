#include <iostream>

int main() {
  double cm, in;
  std::cout << "Introduzca longitud: ";
  std::cin >> cm;
  std::cout << cm << " cm = " << round((cm / 2.54) * 100) / 100 << " in" << std::endl;
  return 0;
}
