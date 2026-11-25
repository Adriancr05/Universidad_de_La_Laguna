#include <string>

bool is_leap_year(const int year) {
    return year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
}

bool is_valid_date(int d, int m, int y) {
  if (y < 0) {
    return false;
  }
  if (m == 2) {
    return ((d >= 1 && d <= 28) || (d == 29 && is_leap_year(y)));
  } else {
    switch (m) {
      case 4: case 6: case 9: case 11:
        return d >= 1 && d <= 30 && m >= 1 && m <= 12;
      default:
        return d >= 1 && d <= 31 && m >= 1 && m <= 12;
    }
  }
}
