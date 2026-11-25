#ifndef CIRCLE_H
#define CIRCLE_H

class Circle {
 public:
  Circle() : centre_(0.0, 0.0), radius_(0.0), colour_(0) {}
  Circle(const double xcoor, const double ycoor, const double radius, const int
         colour) : centre_(xcoor, ycoor), radius_(radius), colour_(colour) {}
  void Print() const;
  double Area() const;
  double Perimeter() const;
  bool IsInside(const Point2D& point) const;
 private:
  Point2D centre_;
  double radius_;
  int colour_;
};

#endif
