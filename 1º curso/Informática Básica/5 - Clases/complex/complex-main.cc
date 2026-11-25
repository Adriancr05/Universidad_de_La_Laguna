#include <iostream>

#include "complex.h"

int main() {
  Complex first_complex{4, 5}, second_complex{7, -8};
  Complex result;
  result = first_complex + second_complex;
  std::cout << result << std::endl;
  result = first_complex - second_complex;
  std::cout << result << std::endl;
  return 0;
}
