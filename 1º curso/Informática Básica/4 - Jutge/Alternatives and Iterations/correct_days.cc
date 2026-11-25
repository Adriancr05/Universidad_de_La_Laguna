#include <iostream>
#include <string>

bool is_leap_year(const int year) {
    return year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
}

bool is_valid_date(const int day, const int month, const int year) {
  if (year < 0) {
    return false;
  }
  if (month == 2) {
    return ((day >= 1 && day <= 28) || (day == 29 && is_leap_year(year)));
  } else {
    switch (month) {
      case 4: case 6: case 9: case 11:
        return day >= 1 && day <= 30 && month >= 1 && month <= 12;
      default:
        return day >= 1 && day <= 31 && month >= 1 && month <= 12;
    }
  }
}

int main() {
  int day, month, year;
  while (std::cin >> day >> month >> year) {
    if (is_valid_date(day, month, year)) {
      std::cout << "Correct Date" << std::endl;
    } else {
      std::cout << "Incorrect Date" << std::endl;
    }
  }
}
