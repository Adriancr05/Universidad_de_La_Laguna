#include <iostream>

int main() {
  double lado1, lado2, lado3;
  std::cout << "Introduzca lado1: ";
  std::cin >> lado1;
  std::cout << "Introduzca lado2: ";
  std::cin >> lado2;
  std::cout << "Introduzca lado3: ";
  std::cin >> lado3;

  if (lado1 >= lado2 + lado3) {
    std::cout << "No es un triangulo válido" << std::endl;
  }
  else if (lado2 >= lado1 + lado3) {
    std::cout << "No es un triangulo válido" << std::endl;
  }
  else if (lado3 >= lado1 + lado2) {
    std::cout << "No es un triangulo válido" << std::endl;
  }

  else {
    if (lado1 == lado2 && lado1 == lado3) {
      std::cout << "El triángulo es equilátero" << std::endl;
    }
    else if (lado1 == lado2) {
      std::cout << "El triángulo es isósceles" << std::endl;
    }
    else if (lado2 == lado3) {
      std::cout << "El triángulo es isósceles" << std::endl;
    }
    else if (lado1 == lado3) {
      std::cout << "El triángulo es isósceles" << std::endl;
    }
    else {
      std::cout << "El triangulo es escaleno" << std::endl;
    }
  }

  return 0;
}
