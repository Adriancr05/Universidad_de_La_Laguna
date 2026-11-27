#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <queue>
#include <map>

#include "BigNumber.h"
#include "BigUnsigned.h"
#include "BigInteger.h"
#include "BigRational.h"
#include "BigNumberException.h"
#include "RPN.h"
#include "tools.h"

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
  try {
    switch (base) {
      case 2: print_result<2>(is, os, base); break;
      case 8: print_result<8>(is, os, base); break;
      case 10: print_result<10>(is, os, base); break;
      case 16: print_result<16>(is, os, base); break;
      default: std::cerr << "Error: El programa no soporta esta base" << std::endl; return 1;
    }
  } catch (const std::exception& e) {
    std::cerr << e.what() << std::endl;
    return 1;
  }
  is.close();
  os.close();
  return 0;
}
