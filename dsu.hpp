#ifndef DSU_HPP
#define DSU_HPP

#include <cstddef>
#include <cassert>
#include <cstring>

class DSU {
public:
  DSU(std::size_t n) : n(n), parent(new std::ptrdiff_t[n]) {
    assert(n>0);
    std::memset(parent, -1, n * sizeof(std::ptrdiff_t));
  }

  ~DSU() { delete[] parent; }

  std::size_t find(std::size_t a) noexcept {
    assert(a<n);
    while (parent[a] >= 0) {
      std::ptrdiff_t p = parent[a];
      if (parent[p] >= 0) parent[a] = parent[p];
      a = p;
    }
    return a;
  }
  
  void union1(std::size_t a, std::size_t b) noexcept {
    assert(a<n&&b<n);
    std::size_t u = find(a), v = find(b);
    if (u == v) return;
    if (parent[u] < parent[v]) swap(u, v);
    if (parent[u] == parent[v]) --parent[v];
    parent[u] = v;
  }
private:
  void swap(std::size_t& a, std::size_t& b) const noexcept {
    std::size_t t = a;
    a = b;
    b = t;
  }
private:
  std::size_t n;
  std::ptrdiff_t* parent;
};

#endif
