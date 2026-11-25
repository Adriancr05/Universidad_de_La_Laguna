#include <iostream>

int main() {
  int numero, suma = 0;
  std::cout << "Número: ";
  std::cin >> numero;
  for (int i = 1; i <= numero; i++) {
    suma += i;
  }
  std::cout << suma << std::endl;
  return 0;
}
