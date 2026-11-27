#include "point_set.h"

namespace EMST {
  point_set::point_set() : CyA::point_vector(), emst_() {}

  point_set::point_set(const CyA::point_vector &points) : CyA::point_vector(points) {}

  point_set::~point_set(void) {}

  void point_set::EMST(void) {
    CyA::arc_vector av;
    compute_arc_vector(av);
    forest st;
    for (const CyA::point& p : *this) {
      sub_tree s;
      s.add_point(p);
      st.push_back(s);
    }
    for (const CyA::weigthed_arc& a : av) {
      int i, j;
      find_incident_subtrees(st, a.second, i, j);
      if (i != j) {
        merge_subtrees(st, a.second, i, j);
      }
    }
    emst_ = st[0].get_arcs();
  }

  void point_set::write_tree(std::ostream& os) const {
    std::map<CyA::point, char> points;
    os << "graph {" << std::endl;
    for (int i = 0; i < this->size(); ++i) {
      const auto& point = (*this)[i];
        char label = 'a' + i;
        os << "  " << label << " [pos=\"" << point.first << ',' << point.second << "!\"]" << std::endl;
        points.insert({point, label});
    }
    for (const auto& arc : emst_) {
      os << "  " << points[arc.first] <<  " -- " << points[arc.second] << std::endl;
    }
    os << "}" << std::endl;
  }

  void point_set::write(std::ostream& os) const {
    using ::operator<<;
    for (const auto& arc : emst_) {
      os << '(' << arc.first << ") -> (" << arc.second << ')' << std::endl;
    }
    os << std::endl << std::fixed << std::setprecision(2) << get_cost() << std::endl;
  }

  void point_set::compute_arc_vector(CyA::arc_vector& av) const {
    av.clear();
    const int n = size();
    for (int i = 0; i < n - 1; ++i) {
      const CyA::point& p_i = (*this)[i];
      for (int j = i + 1; j < n; ++j) {
        const CyA::point& p_j = (*this)[j];
        const double dist = euclidean_distance(std::make_pair(p_i, p_j));
        av.push_back(std::make_pair(dist, std::make_pair(p_i, p_j)));
      }
    }
    std::sort(av.begin(), av.end());
  }

  void point_set::find_incident_subtrees(const forest& st, const CyA::arc& a, int& i, int& j) const {
    i = -1;
    j = -1;
    for (int idx = 0; idx < st.size(); ++idx) {
      const sub_tree& tree = st[idx];
      if (tree.contains(a.first)) {
        i = idx;
      }
      if (tree.contains(a.second)) {
        j = idx;
      }
      if (i != -1 && j != -1) {
        break;
      }
    }
  }

  void point_set::merge_subtrees(forest& st, const CyA::arc& a, int i, int j) const {
    st[i].merge(st[j], std::make_pair(euclidean_distance(a), a));
    st.erase(st.begin() + j);
  }

  double point_set::compute_cost(void) const {
    double total = 0.0;
    for (const auto& arc : emst_) {
      total += euclidean_distance(arc);
    }
    return total;
  }

  double point_set::euclidean_distance(const CyA::arc& a) const {
    return sqrt((a.first.first - a.second.first) * (a.first.first - a.second.first) + (a.first.second - a.second.second) * (a.first.second - a.second.second));
  }

  std::istream& operator>>(std::istream& is, point_set& emst) {
    using ::operator>>;
    CyA::point_vector ps;
    is >> ps;
    emst = point_set {ps};
    return is;
  }

  std::ostream& operator<<(std::ostream& os, const point_set& emst) {
    emst.write(os);
    return os;
  }
}
