#ifndef DATE_H
#define DATE_H

class Date {
 public:
  Date() : day_(0), month_(0), year_(0) {}
  Date(const int day, const int month, const int year);
  int day() const { return day_; }
  int month() const { return month_; }
  int year() const { return year_; }
  void ChangeDate(int new_day, int new_month, int new_year);
  friend std::ostream& operator<<(std::ostream& out, const Date& date);
 private:
  int day_;
  int month_;
  int year_;
  bool IsLeapYear() const;
  bool IsValidDate(const int day, const int month, const int year) const;
};

#endif
