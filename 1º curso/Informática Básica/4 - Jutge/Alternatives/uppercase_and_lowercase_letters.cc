#include <iostream>

int main() {
  char letter, uppercase_letter, lowercase_letter;
  std::cin >> letter;
  uppercase_letter = toupper(letter);
  lowercase_letter = tolower(letter);
  if (letter == uppercase_letter) {
    std::cout << lowercase_letter << std::endl;
  }
  else {
    std::cout << uppercase_letter << std::endl;
  }
  return 0;
}
