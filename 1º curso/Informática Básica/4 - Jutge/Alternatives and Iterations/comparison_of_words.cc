#include <iostream>
#include <string>

int main() {
  std::string a, b;
  std::cin >> a >> b;
  if (a != b) {
    int i = 0;
    while (true) {
      if (static_cast<int>(a[i]) < static_cast<int>(b[i])) {
        std::cout << a << " < " << b << std::endl;
        break;
      }
      else if (static_cast<int>(a[i]) > static_cast<int>(b[i])) {
        std::cout << a << " > " << b << std::endl;
        break;
      }
      i++;
    }
  }
  else {
    std::cout << a << " = " << b << std::endl;
  }
  return 0;
}
