#include <iostream>
#include <string>

int main() {
  std::string x, y = "";
  while (std::cin >> x) {
    y += x;
  }
  int a = 0;
  for (int i = 0; i < y.size(); i++) {
    if (y[i] == 'a') {
      a++;
    }
  }
  std::cout << a << std::endl;
  return 0;
}
