#ifndef QUEUE_HPP
#define QUEUE_HPP

#include <initializer_list>
#include <cstddef>
#include <cstring>
#include <cassert>

inline size_t min(size_t a, size_t b) noexcept {
  return b < a ? b : a;
}

class Queue {
public:
  Queue() noexcept : head(0), len(0), cap(0), arr(nullptr) {}
  Queue(size_t cap) : head(0), len(0), cap(cap), arr(cap ? new int[cap] : nullptr) {}

  Queue(std::initializer_list<int> l) : head(0), arr(nullptr) {
    len = cap = l.size();
    if (len) {
      arr = new int[len];
      std::memcpy(arr, l.begin(), len*sizeof(int));
    }
  }

  ~Queue() { delete[] arr; }

  size_t size() const noexcept { return len; }

  int front() const noexcept {
    assert(len>0);
    return arr[head];
  }

  int& front() noexcept {
    assert(len>0);
    return arr[head];
  }

  void push(int a) {
    if (len == cap) grow();
    size_t id = head + len;
    if (id >= cap) id -= cap;
    arr[id] = a;
    ++len;
  }

  void pop() noexcept {
    assert(len>0);
    --len;
    if (++head == cap) head = 0;
  }

  void fit() {
    if (cap == len) return;
    if (!len) {
      delete[] arr;
      arr = nullptr;
      head = cap = 0;
      return;
    }
    int* tmp = new int[len];
    size_t ahead = min(len, cap-head);
    std::memcpy(tmp, arr+head, ahead*sizeof(int));
    if (ahead < len) std::memcpy(tmp+ahead, arr, (len-ahead)*sizeof(int)); 
    delete[] arr;
    arr = tmp;
    head = 0;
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
    head = 0;
  }
private:
  size_t head, len, cap;
  int* arr;  
};

#endif
