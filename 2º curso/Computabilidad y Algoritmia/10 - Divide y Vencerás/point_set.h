#pragma once

#include <iostream>
#include <vector>
#include <utility>
#include <iomanip>
#include <map>

#define MAX_SZ 3
#define MAX_PREC 0

namespace CyA {
  typedef std::pair<double,double> point;
  typedef std::pair<point, point> line;
  typedef std::vector<point> point_vector;

  enum side {
    LEFT = -1,
    CENTER,
    RIGHT
  };

  class point_set : public point_vector {
   public:
    point_set(void);
    point_set(const vector<point> &points);
    ~point_set(void);
    void quickHull(void);
    void write_hull(std::ostream &os) const;
    void write(std::ostream &os) const;
    inline const point_vector& get_hull(void) const { return hull_; }
    inline const point_vector& get_points(void) const { return *this; }

   private:
    point_vector hull_;
    int find_side(const line &l, const point &p) const;
    bool farthest_point(const line &l, int side, point &farthest) const;
    void x_bounds(point &min_x, point &max_x) const;
    void quickHull(const line &l, int side);
    void sort_hull_circular(void);
    point calculate_centroid(const point_vector &points);
    double distance(const line &l, const point &p) const;
    double point_2_line(const line &l, const point &p) const;
  };

  std::istream& operator>>(std::istream& is, point_set& hull);
  std::ostream& operator<<(std::ostream& os, const point_set& hull);
}
