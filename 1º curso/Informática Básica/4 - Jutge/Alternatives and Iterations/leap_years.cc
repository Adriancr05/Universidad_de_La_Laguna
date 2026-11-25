#include <iostream>

bool LeapYear(int year) {
  if (year % 4 == 0) {
    if (year % 100 == 0) {
      if (year % 400 == 0) {
        return true;
      }
      return false;
    }
    return true;
  } else {
    return false;
  }
}

int main() {
  int year;
  std::cin >> year;
  if (LeapYear(year)) {
    std::cout << "YES" << std::endl;
  } else {
    std::cout << "NO" << std::endl;
  }
  return 0;
}
