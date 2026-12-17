#ifndef BIT_HPP
#define BIT_HPP

#include <cstddef>
#include <cassert>

class BIT {
public:
  BIT(std::size_t n) : n(n), arr(new int[n+1]{}) { assert(n>0); }
  ~BIT() { delete[] arr; }

  int query(std::size_t i) const noexcept {
    assert(i<n);
    int sum = 0;
    for (++i; i; i&=(i-1)) sum += arr[i];
    return sum;
  }

  void update(std::size_t i, int d) noexcept {
    assert(i<n);
    for (++i; i <= n; i+=i&-i) arr[i] += d; 
  }
private:
  std::size_t n;
  int* arr;
};

#endif
