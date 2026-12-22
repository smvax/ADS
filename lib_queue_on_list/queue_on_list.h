// Copyright 2026 smvax

#ifndef LIB_QUEUE_ON_LIST_QUEUE_ON_LIST_H_
#define LIB_QUEUE_ON_LIST_QUEUE_ON_LIST_H_

#include <stdexcept>
#include "../lib_singly_linked_list/singly_linked_list.h"

template <class T>
class TQueueOnList {
  TSLList<T> _data;
  size_t _capacity;

 public:
  explicit TQueueOnList(size_t);
  TQueueOnList(const TQueueOnList&) = default;
  ~TQueueOnList() = default;

  inline bool is_empty() const noexcept;
  inline bool is_full() const noexcept;
  inline size_t size() const noexcept;
  inline size_t capacity() const noexcept;
  inline T& front();
  inline void push(const T&);
  inline T pop();
};

template <class T>
TQueueOnList<T>::TQueueOnList(size_t capacity) {
  if (capacity == 0) {
    throw std::invalid_argument("ERROR: Queue capacity can't be 0!");
  }
  _capacity = capacity;
}

template <class T>
inline bool TQueueOnList<T>::is_empty() const noexcept {
  return _data.is_empty();
}
template <class T>
inline bool TQueueOnList<T>::is_full() const noexcept {
  return _data.size() == _capacity;
}
template <class T>
inline size_t TQueueOnList<T>::size() const noexcept {
  return _data.size();
}
template <class T>
inline size_t TQueueOnList<T>::capacity() const noexcept {
  return _capacity;
}
template <class T>
inline T& TQueueOnList<T>::front() {
  if (is_empty()) {
    throw std::underflow_error("ERROR: Queue underflow, can't get front!");
  }
  return _data.head()->data;
}
template <class T>
inline void TQueueOnList<T>::push(const T& val) {
  if (is_full()) {
    throw std::overflow_error("ERROR: Queue overflow, can't push!");
  }
  _data.push_back(val);
}
template <class T>
inline T TQueueOnList<T>::pop() {
  if (is_empty()) {
    throw std::underflow_error("ERROR: Queue underflow, can't pop!");
  }
  return _data.pop_front();
}

#endif  // LIB_QUEUE_ON_LIST_QUEUE_ON_LIST_H_
