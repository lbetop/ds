#ifndef BITSET_HPP
#define BITSET_HPP

#include <cstddef>
#include <cstdint>
#include <cassert>

class Bitset {
public:
  Bitset(std::size_t len) : len(len), arr(new std::uint64_t[(len+63)>>6]{}) {
    assert(len>0);
  }

  ~Bitset() { delete[] arr; }

  std::size_t size() const noexcept { return len; }

  bool operator[](std::size_t i) const noexcept {
    assert(i<len);
    return arr[i>>6]>>(i&63) & 1ULL;
  }

  void set(std::size_t i) noexcept {
    assert(i<len);
    arr[i>>6] |= 1ULL<<(i&63);
  }

  void reset(std::size_t i) noexcept {
    assert(i<len);
    arr[i>>6] &= ~(1ULL<<(i&63));
  }

  void flip(std::size_t i) noexcept {
    assert(i<len);
    arr[i>>6] ^= 1ULL<<(i&63);
  }
private:
  std::size_t len;
  std::uint64_t* arr;
};

#endif
