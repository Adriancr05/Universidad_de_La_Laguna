/**
  * Universidad de La Laguna
  * Escuela Superior de Ingeniería y Tecnología
  * Grado en Ingeniería Informática
  * Informática Básica 2023-2024
  *
  * @file 08.cc
  * @author Adrián Castro Rodríguez alu0101649931@ull.edu.es
  * @date Oct 23 2023
  * @brief The program reads the current time and a number of hours and shows the time it will be.
  * @bug There are no known bugs
  * @see https://docs.google.com/document/d/1IVXL8p2OQH20hNdabSTur1dDnDyKI8XYvHtJt19KTjg/edit#heading=h.gjdgxs
  */

#include <iostream>

int main() {
  int hora_actual, cantidad_de_horas;
  std::cout << "Hora actual: ";
  std::cin >> hora_actual;
  std::cout << "Cantidad de horas: ";
  std::cin >> cantidad_de_horas;
  std::cout << "En " << cantidad_de_horas << " horas, el reloj marcará las " << (hora_actual + cantidad_de_horas) % 24 << std::endl;
  return 0;
}
