#ifndef EYTZINGER_ARRAY_HPP
#define EYTZINGER_ARRAY_HPP

#include <cstddef>
#include <cassert>
#include <new>
#include <climits>

class EytzingerArray {
public:
  EytzingerArray(const int* a, std::size_t len) : len(len), arr(new (std::align_val_t{64}) int[len+1]) {
    assert(a && len>0 && isSorted(a, len));
    arr[0] = INT_MAX; // not found flag
    build(a, 0, 1);
  }

  ~EytzingerArray() { operator delete[](arr, std::align_val_t{64}); }

  int query(int x) const noexcept {
    std::size_t i = 1;
    while (i <= len) {
      __builtin_prefetch(arr + i*16); // 16 ints in 1 cache line
      i = 2*i + (arr[i] < x);
    }
    return arr[i >> __builtin_ffsll(~i)];
  }
private:
  std::size_t build(const int* a, std::size_t i, std::size_t j) noexcept {
    if (j <= len) {
      i = build(a, i, 2*j);
      arr[j] = a[i++]; 
      i = build(a, i, 2*j+1);
    }
    return i;
  }

  bool isSorted(const int* arr, std::size_t len) const noexcept {
    for (std::size_t i = 0; i < len - 1; i++)
      if (arr[i] > arr[i+1]) return false;
    return true;   
  }
private:
  std::size_t len;
  int* arr;
};

#endif
