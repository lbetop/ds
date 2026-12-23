#ifndef SPARSE_TABLE_HPP
#define SPARSE_TABLE_HPP

#include <cstddef>
#include <cassert>

class SparseTable {
public:
  SparseTable(const int* a, std::size_t len) : len(len), arr(new int[(log2(len) + 1)*len]) {
    assert(len>0);
    for (std::size_t i = 0; i < len; i++) arr[i] = a[i];
    for (int i = 1; i <= log2(len); i++)
      for (std::size_t j = 0; j <= len-(1ULL<<i); j++)
        arr[i*len+j] = min(arr[(i-1)*len+j], arr[(i-1)*len+j+(1ULL<<(i-1))]);
  }

  ~SparseTable() { delete[] arr; };

  int query(std::size_t l, std::size_t r) const noexcept {
    assert(l<r&&r<=len);
    int i = log2(r-l);
    return min(arr[i*len+l], arr[i*len+r-(1ULL<<i)]);
  }
private:
  int log2(std::size_t a) const noexcept { return 63ULL - __builtin_clzll(a); }
  int min(int a, int b) const noexcept { return b < a ? b : a; }
private:
  std::size_t len;
  int* arr;
};

#endif
