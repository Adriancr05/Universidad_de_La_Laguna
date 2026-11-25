#include <iostream>

#include "date.h"

Date::Date(const int day, const int month, const int year){
  if (Date::IsValidDate(day, month, year)) {
    day_ = day;
    month_ = month;
    year_ = year;
  } else {
    std::cout << "Fecha no válida" << std::endl;
  }
}

void Date::ChangeDate(int new_day, int new_month, int new_year) {
  if (Date::IsValidDate(new_day, new_month, new_year)) {
    day_ = new_day;
    month_ = new_month;
    year_ = new_year;
  } else {
    std::cout << "Fecha no válida" << std::endl;
  }
}

bool Date::IsLeapYear() const {
    return year_ % 4 == 0 && (year_ % 100 != 0 || year_ % 400 == 0);
}

bool Date::IsValidDate(const int day, const int month, const int year) const {
  if (year < 0) {
    return false;
  }
  if (month == 2) {
    return ((day >= 1 && day <= 28) || (day == 29 && Date::IsLeapYear()));
  } else {
    switch (month) {
      case 4: case 6: case 9: case 11:
        return day >= 1 && day <= 30 && month >= 1 && month <= 12;
      default:
        return day >= 1 && day <= 31 && month >= 1 && month <= 12;
    }
  }
}

std::ostream& operator<<(std::ostream& out, const Date& date) {
  return out << date.day() << "-" << date.month() << "-" << date.year();
}
