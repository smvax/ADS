// Copyright 2026 smvax

#ifndef LIB_QUEUE_ON_LIST_QUEUE_ON_LIST_H_
#define LIB_QUEUE_ON_LIST_QUEUE_ON_LIST_H_

#include <stdexcept>

template <class T>
class TQueueOnList {
  T* _data;
  size_t _size;
  size_t _front;
  size_t _back;
  bool _is_empty;

 public:
  explicit TQueueOnList(size_t);
  TQueueOnList(const TQueueOnList&);
  ~TQueueOnList();

  inline bool is_empty() const noexcept;
  inline bool is_full() const noexcept;
  inline size_t size() const noexcept;
  inline T& front();
  inline void push(const T&);
  inline T pop();
};

template <class T>
TQueueOnList<T>::TQueueOnList(size_t size) {
  if (size == 0) {
    throw std::invalid_argument("ERROR: Queue size can't be 0!");
  }
  _size = size;
  _data = new T[size];
  _front = 0;
  _back = 0;
  _is_empty = true;
}
template <class T>
TQueueOnList<T>::TQueueOnList(const TQueueOnList& other)
    : _size(other._size), _front(other._front),
    _back(other._back), _is_empty(other._is_empty) {
  _data = new T[_size];
  for (size_t i = 0; i < _size; ++i) {
    _data[i] = other._data[i];
  }
}
template <class T>
TQueueOnList<T>::~TQueueOnList() {
  delete[] _data;
}

template <class T>
inline bool TQueueOnList<T>::is_empty() const noexcept {
  return _is_empty;
}
template <class T>
inline bool TQueueOnList<T>::is_full() const noexcept {
  return !_is_empty && (_front == _back);
}
template <class T>
inline size_t TQueueOnList<T>::size() const noexcept {
  return _size;
}
template <class T>
inline T& TQueueOnList<T>::front() {
  if (is_empty()) {
    throw std::underflow_error("ERROR: Queue underflow, can't get front!");
  }
  return _data[_front];
}
template <class T>
inline void TQueueOnList<T>::push(const T& val) {
  if (is_full()) {
    throw std::overflow_error("ERROR: Queue overflow, can't push!");
  }
  _data[_back] = val;
  _back = (_back + 1) % _size;
  _is_empty = false;
}
template <class T>
inline T TQueueOnList<T>::pop() {
  if (is_empty()) {
    throw std::underflow_error("ERROR: Queue underflow, can't pop!");
  }
  T val = _data[_front];
  _front = (_front + 1) % _size;
  if (_front == _back) {
    _is_empty = true;
  }
  return val;
}

#endif  // LIB_QUEUE_ON_LIST_QUEUE_ON_LIST_H_
