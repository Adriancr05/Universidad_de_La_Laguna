#include <iostream>

#include "BigUnsigned.h"
#include "BigInteger.h"

// Calcula el mcd de dos números enteros
BigInteger mcd(BigInteger n1, BigInteger n2) {
  BigInteger zero(0);
  if (n1 == zero && n2 == zero) throw std::invalid_argument("Error: No se puede calcular mcd(0, 0)");
  if (n1.get_sign()) n1 = -n1;
  if (n2.get_sign()) n2 = -n2;
  while (n2 > zero) {
    BigInteger temp = n2;
    n2 = n1 % n2;
    n1 = temp;
  }
  return n1;
}

int main() {
  try {
    BigInteger a, b;
    std::cin >> a >> b;
    std::cout << "mcd(" << a << ", " << b << ") = " << mcd(a,b) << std::endl;
  } catch (const std::exception& e) {
    std::cerr << e.what() << std::endl;
    return 1;
  }
  return 0;
}
