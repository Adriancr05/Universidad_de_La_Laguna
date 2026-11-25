/**
  * Universidad de La Laguna
  * Escuela Superior de Ingeniería y Tecnología
  * Grado en Ingeniería Informática
  * Informática Básica 2023-2024
  *
  * @file 02.cc
  * @author Adrián Castro Rodríguez alu0101649931@ull.edu.es
  * @date Oct 23 2023
  * @brief The program reads the radius of a circle and shows its perimeter and area.
  * @bug There are no known bugs
  * @see https://docs.google.com/document/d/1IVXL8p2OQH20hNdabSTur1dDnDyKI8XYvHtJt19KTjg/edit#heading=h.gjdgxs
  */

#include <iostream>
#include <cmath>

int main() {
  const double pi = 3.14159265359;
  double radio;
  std::cout << "Introduzca el radio: ";
  std::cin >> radio;
  std::cout << "Perímetro: " << round(2 * pi * radio * 10) / 10 << std::endl;
  std::cout << "Área: " << round(pi * pow(radio, 2) * 10) / 10 << std::endl;
  return 0;
}
