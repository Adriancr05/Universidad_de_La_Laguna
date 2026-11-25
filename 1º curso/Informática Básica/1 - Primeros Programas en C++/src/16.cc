#include <iostream>

int main() {
  int numero = 1000, suma = 0;
  for (int i = 0; i <= numero; i++) {
    if (i % 3 == 0) {
      suma += i;
    }
    else if (i % 5 == 0) {
      suma += i;
    }
  }
  std::cout << suma << std::endl;
  return 0;
}
