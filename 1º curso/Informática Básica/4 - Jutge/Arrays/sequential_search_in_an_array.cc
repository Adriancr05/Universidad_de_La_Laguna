#include <vector>

bool exists(int x, const std::vector<int>& v) {
  for (const int& component: v) {
    if (component == x) {
      return true;
    }
  }
  return false;
}
