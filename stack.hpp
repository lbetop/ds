#ifndef STACK_HPP
#define STACK_HPP

#include <cstddef>
#include <cassert>
#include <cstring>
#include <initializer_list>

class Stack {
public:
  Stack() noexcept : len(0), cap(0), arr(nullptr) {}
  Stack(std::size_t cap) : len(0), cap(cap), arr(new int[cap]) { assert(cap>0); }

  Stack(std::initializer_list<int> l) : len(l.size()), cap(len), arr(new int[cap]) {
    assert(cap>0);
    std::memcpy(arr, l.begin(), cap*sizeof(int));
  }

  ~Stack() { delete[] arr; }

  std::size_t size() const noexcept { return len; }

  int top() const noexcept {
    assert(len>0);
    return arr[len-1];
  }

  int& top() noexcept {
    assert(len>0);
    return arr[len-1];
  }

  void push(int a) {
    if (len == cap) grow();
    arr[len++] = a;
  }

  void pop() noexcept {
    assert(len>0);
    --len;
  }

  void fit() {
    if (cap == len) return;
    int* tmp = nullptr;
    if ((cap=len)) {
      tmp = new int[cap];
      std::memcpy(tmp, arr, cap*sizeof(int));
    }
    delete[] arr;
    arr = tmp;
  }
private:
  void grow() {
    if (!cap) {
      arr = new int[cap = 1];
      return;
    }
    int* tmp = new int[cap <<= 1];
    std::memcpy(tmp, arr, len*sizeof(int));
    delete[] arr;
    arr = tmp;
  }
private:
  std::size_t len, cap;
  int* arr;
};

#endif
