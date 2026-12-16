// Copyright 2026 smvax

#ifndef LIB_STACK_ON_LIST_STACK_ON_LIST_H_
#define LIB_STACK_ON_LIST_STACK_ON_LIST_H_

#include "../lib_singly_linked_list/singly_linked_list.h"
#include <stdexcept>

template <class T>
class TStackOnList {
  TSLList<T> _data;
  size_t _capacity;

 public:
  explicit TStackOnList(size_t);
  TStackOnList(const TStackOnList&);
  ~TStackOnList() = default;

  inline bool is_empty() const noexcept;
  inline bool is_full() const noexcept;
  inline size_t size() const noexcept;
  inline size_t capacity() const noexcept;
  inline T& top();
  inline void push(const T&);
  inline T pop();
};

template <class T>
TStackOnList<T>::TStackOnList(size_t capacity) {
  if (capacity == 0) {
    throw std::invalid_argument("ERROR: Stack capacity can't be 0!");
  }
  _capacity = capacity;
}
template <class T>
TStackOnList<T>::TStackOnList(const TStackOnList& other)
    : _data(other._data), _capacity(other._capacity) {}

template <class T>
inline bool TStackOnList<T>::is_empty() const noexcept {
  return _data.is_empty();
}
template <class T>
inline bool TStackOnList<T>::is_full() const noexcept {
  return _data.size() == _capacity;
}
template <class T>
inline size_t TStackOnList<T>::size() const noexcept {
  return _data.size();
}
template <class T>
inline size_t TStackOnList<T>::capacity() const noexcept {
  return _capacity;
}
template <class T>
inline T& TStackOnList<T>::top() {
  if (is_empty()) {
    throw std::underflow_error("ERROR: Stack underflow, can't get top!");
  }
  return _data.head()->data;
}
template <class T>
inline void TStackOnList<T>::push(const T& val) {
  if (is_full()) {
    throw std::overflow_error("ERROR: Stack overflow, can't push!");
  }
  _data.push_front(val);
}
template <class T>
inline T TStackOnList<T>::pop() {
  if (is_empty()) {
    throw std::underflow_error("ERROR: Stack underflow, can't pop!");
  }
  return _data.pop_front();
}

#endif  // LIB_STACK_ON_LIST_STACK_ON_LIST_H_
