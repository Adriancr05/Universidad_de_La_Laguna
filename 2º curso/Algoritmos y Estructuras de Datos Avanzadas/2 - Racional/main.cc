#include <iostream>
#include <string>
#include <fstream>

#include "BigUnsigned.h"
#include "BigInteger.h"
#include "BigRational.h"

template <short Base>
void print_result(std::ifstream& is, std::ofstream& os, const int base) {
  BigRational<Base> a, b;
  std::string n1, n2;
  char equal;
  is >> n1 >> equal >> a;
  is >> n2 >> equal >> b;
  os << "Base = " << base << std::endl;
  os << n1 << " = " << a << std::endl;
  os << n2 << " = " << b << std::endl;
  os << n1 << " == " << n2 << ((a == b) ? ": true" : ": false") << std::endl;
  os << n1 << " < " << n2 << ((a < b) ? ": true" : ": false") << std::endl;
  os << n1 << " + " << n2 << " = " << a + b << std::endl;
  os << n1 << " - " << n2 << " = " << a - b << std::endl;
  os << n1 << " * " << n2 << " = " << a * b << std::endl;
  os << n1 << " / " << n2 << " = " << a / b << std::endl;
}

int main(int argc, char* argv[]) {
  if (argc != 2) {
    std::cerr << "Error: Formato incorrecto de entrada" << std::endl;
    return 1;
  }
  short base;
  std::string tmp;
  char equal;
  std::ifstream is(argv[1]);
  if (!is.is_open()) {
    std::cerr << "No se pudo abrir el archivo " << argv[1] << std::endl;
    return 1;
  }
  is >> tmp >> equal >> base;
  if (tmp != "Base" || equal != '=') {
    std::cerr << "Error: Formato incorrecto de entrada" << std::endl;
    return 1;
  }
  std::ofstream os("output.txt");
  if (!os.is_open()) {
    std::cerr << "No se pudo abrir el archivo output.txt" << std::endl;
    return 1;
  }
  if (base != 2 && base != 8 && base != 10 && base != 16) {
    std::cerr << "Error: El programa no soporta esta base" << std::endl;
    return 1;
  }
  try {
    switch (base) {
      case 2: print_result<2>(is, os, base); break;
      case 8: print_result<8>(is, os, base); break;
      case 10: print_result<10>(is, os, base); break;
      case 16: print_result<16>(is, os, base); break;
    }
  } catch (const std::exception& e) {
    std::cerr << e.what() << std::endl;
    return 1;
  }
  is.close();
  os.close();
  return 0;
}
