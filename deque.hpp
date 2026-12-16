#ifndef DEQUE_HPP
#define DEQUE_HPP

#include <cstddef>
#include <initializer_list>
#include <cstring>
#include <cassert>

inline size_t min(size_t a, size_t b) noexcept {
  return b < a ? b : a;
}

class Deque {
public:
  Deque() noexcept : len(0), cap(0), head(0), tail(0), arr(nullptr) {}
  Deque(size_t cap) : len(0), cap(cap), head(0), tail(0), arr(cap ? new int[cap] : nullptr) {}

  Deque(std::initializer_list<int> l) : head(0), tail(0), arr(nullptr) {
    len = cap = l.size();
    if (cap) {
      arr = new int[cap];
      std::memcpy(arr, l.begin(), cap*sizeof(int));
      tail = cap - 1;
    }
  }

  ~Deque() { delete[] arr; }

  size_t size() const noexcept { return len; }

  int front() const noexcept {
    assert(len>0);
    return arr[head];
  }

  int& front() noexcept {
    assert(len>0);
    return arr[head];
  }

  int back() const noexcept {
    assert(len>0);
    return arr[tail];
  }

  int& back() noexcept {
    assert(len>0);
    return arr[tail];
  }
  
  void push_front(int a) {
    if (len == cap) grow();
    if (!len++) {
      arr[head = tail = 0] = a;
      return;
    }
    if (!head--) head = cap - 1;
    arr[head] = a;
  }

  void push_back(int a) {
    if (len == cap) grow();
    if (!len++) {
      arr[head = tail = 0] = a;
      return;
    }
    if (++tail == cap) tail = 0; 
    arr[tail] = a;
  }

  void pop_front() noexcept {
    assert(len>0);
    --len;
    if (++head == cap) head = 0;
  }

  void pop_back() noexcept {
    assert(len>0);
    --len;
    if (!tail--) tail = cap - 1;
  }

  void fit() {
    if (len == cap) return;
    if (!len) {
      delete[] arr;
      arr = nullptr;
      head = tail = cap = 0;
      return;
    }
    int* tmp = new int[len];
    size_t ahead = min(len, cap-head);
    std::memcpy(tmp, arr+head, ahead*sizeof(int)); 
    if (ahead < len) std::memcpy(tmp+ahead, arr, (tail+1)*sizeof(int));
    delete[] arr;
    arr = tmp;
    head = 0, tail = len - 1;
    cap = len;
  }
private:
  void grow() {
    if (!arr) {
      arr = new int[cap = 1];
      return;
    }
    int* tmp = new int[cap <<= 1];
    std::memcpy(tmp, arr+head, (len-head)*sizeof(int));
    if (head) std::memcpy(tmp+len-head, arr, head*sizeof(int));
    delete[] arr;
    arr = tmp;
    head = 0, tail = len - 1;
  }
private:
  size_t len, cap, head, tail;
  int* arr;
};

#endif
