#include <iostream>

int main() {
  int primer_numero, segundo_numero;
  std::cin >> primer_numero >> segundo_numero;
  if (primer_numero >= segundo_numero) {
    std::cout << primer_numero << std::endl;
  }
  else {
    std::cout << segundo_numero << std::endl;
  }
}
