#ifndef SEGMENT_TREE_HPP
#define SEGMENT_TREE_HPP

#include <cstddef>
#include <cassert>
#include <climits>
#include <initializer_list>

class SegmentTree {
private:
  using st = std::size_t;
public:
  SegmentTree(st len) : len(len), arr(new int[4*len]) { 
    assert(len>0);
    for (st i = 0; i < 4*len; i++) arr[i] = INT_MAX;
  }

  SegmentTree(std::initializer_list<int> l) : len(l.size()), arr(new int[4*len]) {
    assert(len>0);
    build(l.begin(), 0, len-1, 0);
  }

  ~SegmentTree() { delete[] arr; }

  int query(st l, st r) const noexcept {
    assert(r<len&&l<=r);
    return query1(l, r, 0, len-1, 0);
  }

  void update(st i, int val) noexcept {
    assert(i<len);
    update1(0, len-1, i, val, 0);
  }
private:
  void build(const int* a, st l, st r, st i) noexcept {
    if (l == r) {
      arr[i] = a[l];
      return;
    }
    st m = l + (r-l)/2;
    build(a, l, m, 2*i+1);
    build(a, m+1, r, 2*i+2);
    arr[i] = min(arr[2*i+1], arr[2*i+2]);
  }

  int query1(st l, st r, st l1, st r1, st i) const noexcept {
    if (l>r1||r<l1) return INT_MAX;
    if (l<=l1&&r>=r1) return arr[i];
    st m = l1 + (r1-l1)/2;
    return min(query1(l, r, l1, m, 2*i+1), query1(l, r, m+1, r1, 2*i+2));
  }

  int update1(st l, st r, st i, int val, st i1) noexcept {
    if (i<l||i>r) return arr[i1];
    if (l==r) return arr[i1] = val;
    st m = l + (r-l)/2;
    return arr[i1] = min(update1(l, m, i, val, 2*i1+1), update1(m+1, r, i, val, 2*i1+2));
  }

  int min(int a, int b) const noexcept {
    return b < a ? b : a;
  }
private:
  st len;
  int* arr;
};

#endif
