#include <iostream>
#include <string>

int main() {
  std::string n;
  int x = 0, y = 0;
  std::cin >> n;
  for (int i = 0; i < n.size(); i++) {
    if (n[i] == 'n') {
      y--;
    }
    else if (n[i] == 's') {
      y++;
    }
    else if (n[i] == 'e') {
      x++;
    }
    else if (n[i] == 'w') {
      x--;
    }
  }
  std::cout << "(" << x << ", " << y << ")" << std::endl;
  return 0;
}
