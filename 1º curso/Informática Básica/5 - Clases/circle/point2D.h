#ifndef POINT2D
#define POINT2D

class Point2D {
 public:
  Point2D(double xcoor, double ycoor) : xcoor_(xcoor), ycoor_(ycoor) {}
  void Show();
  void Move(const double new_xcoor, const double new_ycoor);
  double Distance(const Point2D& first_point, const Point2D& second_point);
  Point2D MiddlePoint(const Point2D& first_point, const Point2D& second_point);
 private:
  double xcoor_;
  double ycoor_;
};

#endif
