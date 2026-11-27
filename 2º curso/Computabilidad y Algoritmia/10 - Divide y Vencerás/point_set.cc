#include "point_set.h"

namespace CyA {
  point_set::point_set(void) : point_vector(), hull_() {}

  point_set::point_set(const vector<point> &points) : point_vector(points), hull_() {}

  point_set::~point_set(void) {}

  void point_set::quickHull(void) {
    hull_.clear();
    CyA::point min_x_point;
    CyA::point max_x_point;
    x_bounds(min_x_point, max_x_point);
    quickHull(CyA::line(min_x_point, max_x_point), side::LEFT);
    quickHull(CyA::line(min_x_point, max_x_point), side::RIGHT);
    std::sort(hull_.begin(), hull_.end());
    hull_.erase(std::unique(hull_.begin(), hull_.end()), hull_.end());
    sort_hull_circular();
  }

  void point_set::write_hull(std::ostream &os) const {
    std::map<point, char> points;
    os << "graph {" << std::endl;
    for (int i = 0; i < get_points().size(); ++i) {
      const auto& point = get_points()[i];
        char label = 'a' + i;
        os << "  " << label << " [pos=\"" << point.first << ',' << point.second << "!\"]" << std::endl;
        points.insert({point, label});
    }
    for (int i = 0; i < hull_.size(); i++) {
      os << "  " << points[hull_[i]] <<  " -- " << ((i == hull_.size() - 1) ? points[hull_[0]] : points[hull_[i + 1]]) << std::endl;
    }
    os << "}" << std::endl;
  }

  void point_set::write(std::ostream &os) const {
    for (const point& p : hull_) {
      os << '(' << std::setw(MAX_SZ) << std::fixed << std::setprecision(MAX_PREC) << p.first << ", " << std::setw(MAX_SZ) << std::fixed << std::setprecision(MAX_PREC) << p.second << ')' << std::endl;
    }
  }

  int point_set::find_side(const line &l, const point &p) const {
    const point &p1 = l.first;
    const point &p2 = l.second;
    double determinant = (p.second - p1.second) * (p2.first - p1.first) - (p2.second - p1.second) * (p.first - p1.first);
    if (determinant > 0) {
      return side::LEFT;
    } else if (determinant < 0) {
      return side::RIGHT;
    } else {
      return side::CENTER;
    }
  }

  bool point_set::farthest_point(const CyA::line &l, int side, CyA::point &farthest) const {
    farthest = CyA::point_vector::at(0);
    double max_dist = 0;
    bool found = false;
    for (const CyA::point &p : *this) {
      const double dist = distance(l, p);
      if (find_side(l, p) == side && dist > max_dist) {
        farthest = p;
        max_dist = dist;
        found = true;
      }
    }
    return found;
  }

  void point_set::x_bounds(point &min_x, point &max_x) const {
    min_x = get_points()[0];
    max_x = get_points()[0];
    for (int i = 1; i < get_points().size(); i++) {
      if (get_points()[i].first < min_x.first) {
        min_x = get_points()[i];
      }
      if (get_points()[i].first > max_x.first) {
        max_x = get_points()[i];
      }
    }
  }

  void point_set::quickHull(const CyA::line &l, int side) {
    CyA::point farthest;
    if (farthest_point(l, side, farthest)) {
      quickHull(CyA::line(l.first, farthest), -find_side(CyA::line(l.first, farthest), l.second));
      quickHull(CyA::line(farthest, l.second), -find_side(CyA::line(farthest, l.second), l.first));
    } else {
      hull_.push_back(l.first);
      hull_.push_back(l.second);
    }
  }

  void point_set::sort_hull_circular() {
    if (hull_.size() < 2) {
      return;
    }
    const point centroid = calculate_centroid(hull_);
    auto polar_angle = [&centroid](const point &a, const point &b) {
      double angle_a = atan2(a.second - centroid.second, a.first - centroid.first);
      double angle_b = atan2(b.second - centroid.second, b.first - centroid.first);
      return angle_a < angle_b;
    };
    std::sort(hull_.begin(), hull_.end(), polar_angle);
  }

  point point_set::calculate_centroid(const point_vector &points) {
    double sum_x = 0, sum_y = 0;
    for (const auto &p : points) {
      sum_x += p.first;
      sum_y += p.second;
    }
    return {sum_x / points.size(), sum_y / points.size()};
  }

  double point_set::distance(const CyA::line &l, const CyA::point &p) const {
    return fabs(point_2_line(l, p));
  }

  double point_set::point_2_line(const CyA::line &l, const CyA::point &p) const {
    const CyA::point &p1 = l.first;
    const CyA::point &p2 = l.second;
    return (p.second - p1.second) * (p2.first - p1.first) - (p2.second - p1.second) * (p.first - p1.first);
  }

  std::istream& operator>>(std::istream& is, point_set& hull) {
    point_vector ps;
    int n;
    is >> n;
    for (int i = 0; i < n; ++i) {
      point p;
      is >> p.first >> p.second;
      ps.push_back(p);
    }
    hull = point_set(ps);
    return is;
  }

  std::ostream& operator<<(std::ostream& os, const point_set& hull) {
    hull.write(os);
    return os;
  }
}
