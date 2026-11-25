#include <iostream>
#include <cmath>

int main() {
  double cateto_a, cateto_b;
  std::cout << "Introduzca cateto a: ";
  std::cin >> cateto_a;
  std::cout << "Introduzca cateto b: ";
  std::cin >> cateto_b;
  std::cout << "El valor de la hipotenusa es: " << round(sqrt(pow(cateto_a, 2) + pow(cateto_b, 2)) * 100) / 100 << std::endl;
  return 0;
}
