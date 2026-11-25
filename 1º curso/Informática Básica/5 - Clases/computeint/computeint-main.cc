#include <iostream>

#include "computeint.h"

int main() {
  ComputeInt compute_integer{10};
  std::cout << compute_integer.Factorial() << std::endl;
  std::cout << compute_integer.SumSerie() << std::endl;
  std::cout << compute_integer.IsPrime() << std::endl;
  std::cout << compute_integer.AreRelativePrimes(7) << std::endl;
  return 0;
}
