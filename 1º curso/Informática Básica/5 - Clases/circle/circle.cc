#include <iostream>
#include <cmath>

#include "point2D.h"
#include "circle.h"

const double Pi {acos(-1)};
constexpr int red {0};
constexpr int green {1};
constexpr int blue {2};

void Circle::Print() const {
  std::cout << "Centro: ";
  centre_.Show();
  std::cout << "Radio: " << radius_ << std::endl;
  if (colour_ == red) {
    std::cout << "Color: rojo" << std::endl;
  } else if (colour_ == green) {
    std::cout << "Color: verde" << std::endl;
  } else if (colour_ == blue) {
    std::cout << "Color: azul" << std::endl;
  }
}

double Circle::Area() const {
  return Pi * radius_ * radius_;
}

double Circle::Perimeter() const {
  return 2 * Pi * radius_;
}

bool Circle::IsInside(const Point2D& point) const {
  return Point2D::Distance(centre_, point) <= radius_;
}
