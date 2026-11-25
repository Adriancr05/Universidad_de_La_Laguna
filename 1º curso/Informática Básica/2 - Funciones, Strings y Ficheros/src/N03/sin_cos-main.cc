/**
  * Universidad de La Laguna
  * Escuela Superior de Ingeniería y Tecnología
  * Grado en Ingeniería Informática
  * Informática Básica 2023-2024
  *
  * @author Adrián Castro Rodríguez au0101649931@ull.edu.es
  * @date Nov 5 2023
  * @brief The program reads an angle an a number and shows an aproximation of the sin and cosine based on the Taylor's series.
  * @bug There are no known bugs
  */


#include <iostream>
#include <cstdlib>
#include <string>
#include <cmath>

#include "sin_cos-functions.h"

int main(int argc, char* argv[]) {
  Usage(argc, argv);
  double x {std::stod(argv[1])};
  int m {std::stoi(argv[2])};
  if (!CheckParameters(m)) {
    std::cout << "Tiene que haber al menos una iteración.";
  }
  std::cout << "Seno aproximado: " << SenoAprox(x, m) << ".     " << "Error cometido: " << Error(std::sin(x), SenoAprox(x, m)) << "." << std::endl;
  std::cout << "Coseno aproximado: " << CosenoAprox(x, m) << ".     " << "Error cometido: " << Error(std::cos(x), CosenoAprox(x, m)) << "." << std::endl;
  return 0;
}
