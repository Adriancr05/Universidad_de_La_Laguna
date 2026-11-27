#pragma once

#include "Sequence.h"

namespace SortingAlgorithms {
  template <typename Key>
  void insertion(staticSequence<Key>& s, const int n) {
    for (int i = 1; i < n; i++) {
      Key x = s[i];
      int j = i - 1;
      while (j >= 0 && x < s[j]) {
        s[j + 1] = s[j];
        j--;
      }
      s[j + 1] = x;
    }
  }

  template <typename Key>
  void shake_sort(staticSequence<Key>& s, const int n) {
    int ini = 1, end = n - 1, cam = n;
    while (ini < end) {
      for (int j = end; j >= ini; j--) {
        if (s[j] < s[j - 1]) {
          s.swap(j - 1, j);
          cam = j;
        }
      }
      ini = cam + 1;
      for (int j = ini; j <= end; j++) {
        if (s[j] < s[j - 1]) {
          s.swap(j - 1, j);
          cam = j;
        }
      }
      end = cam - 1;
    }
  }

  template <typename Key>
  void quick_sort(staticSequence<Key>& s, const int ini, const int end) {
    int i = ini, f = end, p = s[(i + f) / 2];
    while (i <= f) {
      while (s[i] < p) i++;
      while (s[f] > p) f--;
      if (i <= f) {
        s.swap(i, f);
        i++;
        f--;
      }
    }
    if (ini < f) quick_sort(s, ini, f);
    if (i < end) quick_sort(s, i, end);
  }

  template <typename Key>
  void down(int i, staticSequence<Key>& s, const int n) {
    while (2 * i <= n) {
      int h, h1 = 2 * i, h2 = h1 + 1;
      if (h1 == n) h = h1;
      else if (s[h1] > s[h2]) h = h1;
      else h = h2;
      if (s[h] <= s[i]) break;
      else {
        s.swap(i, h);
        i = h;
      }
    }
  }

  template <typename Key>
  void heap_sort(staticSequence<Key>& s, const int n) {
    for (int i = n / 2; i >= 0; i--) {
      down(i, s, n);
    }
    for (int i = n - 1; i > 0; i--) {
      s.swap(0, i);
      down(0, s, i - 1);
    }
  }

  template <typename Key>
  void shell_sort(staticSequence<Key>& s, const int n, const double alpha) {
    int delta = n;
    while (delta > 1){
      delta = static_cast<int>(delta * alpha);
      delta = std::max(1, delta);
      for (int i = delta; i < n; i++){
        Key x = s[i];
        int j = i;
        while ((j >= delta) && (x < s[j - delta])){
          s[j] = s[j - delta];
          j = j - delta;
        }
        s[j] = x;
      }
    }
  }
}
