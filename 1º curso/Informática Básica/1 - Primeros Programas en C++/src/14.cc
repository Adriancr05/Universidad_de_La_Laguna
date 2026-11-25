#include <iostream>

int Factorial(int numero) {
  int factorial = 1;
  for (int i = 1; i <= numero; i++) {
    factorial *= i;
  }
  return factorial;
}

int main() {
  int numero;
  std::cout << "Número: ";
  std::cin >> numero;
  std::cout << Factorial(numero) << std::endl;
  return 0;
}
