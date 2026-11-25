#include <iostream>
#include <cmath>

#include "point2D.h"


void Point2D::Show() const {
  std::cout << "(" << xcoor_ << ", " << ycoor_ << ")" << std::endl;
}

void Point2D::Move(double new_xcoor, double new_ycoor) {
  xcoor_ = new_xcoor;
  ycoor_ = new_ycoor;
}

double Point2D::Distance(const Point2D& first_point, const Point2D&
                         second_point) const {
  return sqrt((second_point.xcoor_ - first_point.xcoor_) * (second_point.xcoor_
              - first_point.xcoor_) + (second_point.ycoor_ - first_point.ycoor_)
              * (second_point.ycoor_ - first_point.ycoor_));
}

Point2D Point2D::MiddlePoint(const Point2D& first_point, const Point2D&
                             second_point) const {
  return Point2D(((first_point.xcoor_ + second_point.xcoor_) / 2),
                 ((first_point.ycoor_ + second_point.ycoor_) / 2));
}
