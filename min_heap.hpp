#ifndef MIN_HEAP_HPP
#define MIN_HEAP_HPP

#include <cstddef>
#include <initializer_list>
#include <cstring>
#include <cassert>

class MinHeap {
public:
  MinHeap() noexcept : len(0), cap(0), arr(nullptr) {}
  MinHeap(std::size_t cap) : len(0), cap(cap), arr(cap ? new int[cap] : nullptr) {}

  MinHeap(std::initializer_list<int> l) : len(l.size()), cap(len), arr(nullptr) {
    if (cap) {
      arr = new int[cap];
      std::memcpy(arr, l.begin(), cap*sizeof(int));
      for (std::size_t i = len/2; i-- > 0; ) down(i, cap);
    }
  }
  
  ~MinHeap() { delete[] arr; }

  std::size_t size() const noexcept { return len; }

  int top() const noexcept {
    assert(len>0);
    return arr[0];
  }

  void push(int a) {
    if (len == cap) grow();
    arr[len] = a;
    up(len++);
  }

  void pop() noexcept {
    assert(len>0);
    if (--len > 0) {
      arr[0] = arr[len];
      down(0, len);
    }
  }

  void fix_top(int a) noexcept {
    assert(len>0);
    arr[0] = a;
    down(0, len);
  }

  void fit() {
    if (cap == len) return;
    cap = len;
    if (!cap) {
      delete[] arr;
      arr = nullptr;
      return;
    }
    int* tmp = new int[cap];
    std::memcpy(tmp, arr, cap*sizeof(int));
    delete[] arr;
    arr = tmp;
  }

private:
  void up(std::size_t i) noexcept {
    while (i > 0) {
      std::size_t j = (i-1)/2;
      if (arr[i] >= arr[j]) break;
      swap(i, j);
      i = j;
    }
  }

  void down(std::size_t i, std::size_t n) noexcept {
    while (2*i+1 < n) {
      std::size_t can = i;
      std::size_t l = 2*i+1;
      if (arr[l] < arr[can]) can = l;
      if (l + 1 < n && arr[l + 1] < arr[can]) can = l + 1;
      if (can == i) break;
      swap(i, can);
      i = can;
    }
  }

  void swap(std::size_t i, std::size_t j) noexcept {
    int tmp = arr[i];
    arr[i] = arr[j];
    arr[j] = tmp;
  }

  void grow() {
    if (!arr) {
      arr = new int[cap = 1];
      return;
    }
    cap <<= 1;
    int* tmp = new int[cap]; 
    std::memcpy(tmp, arr, len*sizeof(int));
    delete[] arr;
    arr = tmp;
  }

private:
  std::size_t len, cap;
  int* arr;
};

#endif
