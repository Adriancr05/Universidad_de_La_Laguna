#include <iostream>

int Sumar(int numero) {
  int suma = numero * (numero + 1) / 2;
  return suma;
}

int main() {
  int numero;
  std::cout << "Número: ";
  std::cin >> numero;
  std::cout << Sumar(numero) << std::endl;
  return 0;
}
