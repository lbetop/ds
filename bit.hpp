#ifndef BIT_HPP
#define BIT_HPP

#include <cstddef>
#include <cassert>

class BIT {
public:
  BIT(size_t n) : n(n), arr(new int[n+1]{}) {}
  ~BIT() { delete[] arr; }

  int query(size_t i) const noexcept {
    assert(i<n);
    int sum = 0;
    for (++i; i; i&=(i-1)) sum += arr[i];
    return sum;
  }

  void update(size_t i, int d) noexcept {
    assert(i<n);
    for (++i; i <= n; i+=i&-i) arr[i] += d; 
  }
private:
  size_t n;
  int* arr;
};

#endif
