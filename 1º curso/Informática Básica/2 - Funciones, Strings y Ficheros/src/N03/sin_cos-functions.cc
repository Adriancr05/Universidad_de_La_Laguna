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

void Usage(int argc, char* argv[]) {
  if (argc != 3) {
    std::cout << argv[0] << ": Faltan un ángulo y un número natural respectivamente como parámetros." << std::endl;
    std::cout << "Pruebe " << argv[0] << " --help para más información." << std::endl;
    exit(EXIT_SUCCESS);
  }
  std::string parameter = argv[1];
  if (parameter == "--help") {
    const std::string kHelpText = "Este programa lee un ángulo x y un número m, que el usuario tiene que introducir, y devuelve el seno y el coseno de x calculados mediante n iteraciones de la serie de Taylor y el error cometido en cada caso.";
    std::cout << kHelpText << std::endl;
    exit(EXIT_SUCCESS);
  }
}

bool CheckParameters(int m) {
  if (m > 0) {
    return true;
  }
  else {
    return false;
  }
}

double FactorialReciproco(int exponent) {
  for (int i {1}; i < exponent; i++) {
    exponent *= i;
  }
  return 1.0 / exponent;
}

int Signo(int n) {
  if (n % 2 == 0) {
    return 1;
  }
  else {
    return -1;
  }
}

double SenoAprox(double x, int m) {
  double resultado {0};
  int exponent {1};
  for (int i {0}; i < m; i++) {
    resultado += Signo(i) * (pow(x, exponent) / FactorialReciproco(exponent));
    exponent += 2;
  }
  return resultado;
}

double CosenoAprox(double x, int m) {
  double resultado {0};
  int exponent {0};
  for (int i {0}; i < m; i++) {
    resultado += Signo(i) * (pow(x, exponent) / FactorialReciproco(exponent));
    exponent += 2;
  }
  return resultado;
}

double Error(double f_exacta, double f_aprox) {
  return abs(f_exacta - f_aprox);
}
