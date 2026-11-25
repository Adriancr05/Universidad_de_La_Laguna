#include <iostream>

int logarithm(int argument, const int base) {
  int resultado = 0;
  while (argument >= base) {
    argument /= base;
    resultado++;
  }
  return resultado;
}

int main() {
  int argument, base;
  while (std::cin >> base >> argument) {
    std::cout << logarithm(argument, base) << std::endl;
  }
  return 0;
}
