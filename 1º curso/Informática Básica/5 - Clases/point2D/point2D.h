#ifndef POINT2D_H
#define POINT2D_H

class Point2D {
 public:
  Point2D() : xcoor_(0.0), ycoor_(0.0) {}
  Point2D(const double xcoor, const double ycoor) : xcoor_(xcoor), ycoor_(ycoor)
  {}
  void Show() const;
  void Move(const double new_xcoor, const double new_ycoor);
  double Distance(const Point2D& first_point, const Point2D& second_point)
  const;
  Point2D MiddlePoint(const Point2D& first_point, const Point2D& second_point)
  const;
 private:
  double xcoor_;
  double ycoor_;
};

#endif
