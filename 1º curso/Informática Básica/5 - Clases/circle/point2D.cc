#include <iostream>
#include <cmath>

#include "point2D.h"


Point2D::Show() {
  std::cout << "(" << xcoor_ << ", " << ycoor_ << ")" << std::endl;
}

Point2D::Move(double new_xcoor, double new_ycoor) {
  xcoor_ = new_xcoor;
  ycoor_ = new_ycoor;
}

Point2D::Distance(const Point2D& first_point, const Point2D& second_point) {
  return sqrt((second_point.xcoor_ - first_point.xcoor_) * (second_point.xcoor_
              - first_point.xcoor_) + (second_point.ycoor_ - first_point.ycoor_)
              * (second_point.ycoor_ - first_point.ycoor_));
}

Point2D::MiddlePoint(const Point2D& first_point, const Point2D& second_point) {
  return Point2D(((first_point.xcoor_ + second_point.xcoor_) / 2),
                 ((first_point.ycoor_ + second_point.ycoor_) / 2));
}
