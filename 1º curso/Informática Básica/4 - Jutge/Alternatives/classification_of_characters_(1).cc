#include <iostream>

int main() {
  char vowels[] = {'A', 'E', 'I', 'O', 'U'}, letter, uppercase_letter, lowercase_letter;
  std::cin >> letter;
  uppercase_letter = toupper(letter);
  lowercase_letter = tolower(letter);
  if (letter == uppercase_letter) {
    std::cout << "uppercase" << std::endl;
  }
  else {
    std::cout << "lowercase" << std::endl;
  }
  if (uppercase_letter == 'A' || uppercase_letter == 'E' || uppercase_letter == 'I' || uppercase_letter == 'O' || uppercase_letter == 'U') {
    std::cout << "vowel" << std::endl;
  }
  else {
    std::cout << "consonant" << std::endl;
  }
  return 0;
}
