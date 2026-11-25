/**
  * Universidad de La Laguna
  * Escuela Superior de Ingeniería y Tecnología
  * Grado en Ingeniería Informática
  * Informática Básica 2023-2024
  *
  * @file 05.cc
  * @author Adrián Castro Rodríguez alu0101649931@ull.edu.es
  * @date Oct 23 2023
  * @brief The program reads four numbers ​​and shows their average.
  * @bug There are no known bugs
  * @see https://docs.google.com/document/d/1IVXL8p2OQH20hNdabSTur1dDnDyKI8XYvHtJt19KTjg/edit#heading=h.gjdgxs
  */

#include <iostream>

int main() {
  double primer_valor, segundo_valor, tercer_valor, cuarto_valor;
  std::cout << "Primer valor: ";
  std::cin >> primer_valor;
  std::cout << "Segundo valor: ";
  std::cin >> segundo_valor;
  std::cout << "Tercer valor: ";
  std::cin >> tercer_valor;
  std::cout << "Cuarto valor: ";
  std::cin >> cuarto_valor;
  std::cout << "El promedio es: " << round(((primer_valor + segundo_valor + tercer_valor + cuarto_valor) / 4) * 100) / 100 << std::endl;
  return 0;
}
