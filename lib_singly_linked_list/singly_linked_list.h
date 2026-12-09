// Copyright 2026 smvax

#ifndef LIB_SINGLY_LINKED_LIST_SINGLY_LINKED_LIST_H_
#define LIB_SINGLY_LINKED_LIST_SINGLY_LINKED_LIST_H_

#include <iostream>
#include <stdexcept>
#include <utility>

template <class T>
struct TNode {
  T data;
  TNode* next;

  explicit TNode(const T& value, TNode* next_node = nullptr);
};

template <class T>
TNode<T>::TNode(const T& value, TNode* next_node)
    : data(value), next(next_node) {}

template <class T>
class TSLL {
  TNode<T>* _head;
  TNode<T>* _tail;
  size_t _size;

 public:
  TSLL();
  TSLL(std::initializer_list<T>);
  TSLL(const TSLL&);
  TSLL(TSLL&&) noexcept;
  ~TSLL();

  TSLL& operator=(const TSLL&);
  TSLL& operator=(TSLL&&) noexcept;

  inline size_t size() const noexcept;
  inline TNode<T>* head() const noexcept;
  inline TNode<T>* tail() const noexcept;
  inline bool is_empty() const noexcept;

  void push_front(const T&) noexcept;
  void push_back(const T&) noexcept;
  TNode<T>* insert(const T&, size_t);
  TNode<T>* insert(const T&, TNode<T>*);

  T pop_front();
  T pop_back();
  T erase(size_t);

  TNode<T>* find(const T&) const noexcept;

  bool operator==(const TSLL&) const noexcept;
  bool operator!=(const TSLL&) const noexcept;

  // Iterator:
  template <typename Type, typename NodeType>
  // 2 types for const and non const not to repeat code
  class Iterator {
   private:
    NodeType* _current;

   public:
    explicit Iterator(NodeType* current = nullptr) : _current(current) {}
    Iterator(const Iterator& other) : _current(other._current) {}

    Iterator& operator++() {  // prefix
      if (_current != nullptr) {
        _current = _current->next;
      }
      return *this;
    }
    Iterator operator++(int) {  // postfix
      Iterator tmp = *this;
      ++(*this);
      return tmp;
    }
    Type& operator*() const {
        return _current->data;
    }
    NodeType* operator->() const {
        return _current;
    }
    Iterator& operator=(const Iterator& it) {
      _current = it._current;
      return *this;
    }
    Iterator& operator+=(size_t offset) {
      for (size_t i = 0; i < offset && _current != nullptr; ++i) {
        _current = _current->next;
      }
      return *this;
    }
    Iterator operator+(size_t offset) const {
      Iterator tmp(_current);
      tmp += offset;
      return tmp;
    }

    bool operator==(const Iterator& it) const noexcept {
      return _current == it._current;
    }
    bool operator!=(const Iterator& it) const noexcept {
      return !(*this == it);
    }
  };

  typedef Iterator<T, TNode<T>> iterator;
  typedef Iterator<const T, const TNode<T>> const_iterator;

  iterator begin() noexcept;
  iterator end() noexcept;
  const_iterator begin() const noexcept;
  const_iterator end() const noexcept;
  const_iterator cbegin() const noexcept;
  const_iterator cend() const noexcept;
  // duplicates because automatic & human use

 private:
  bool is_containing_node(TNode<T>*) const noexcept;
};

template <class T>
TSLL<T>::TSLL() : _head(nullptr), _tail(nullptr), _size(0) {}
template <class T>
TSLL<T>::TSLL(std::initializer_list<T> list)
    : _head(nullptr), _tail(nullptr), _size(0) {
  for (const auto& item : list) {
    push_back(item);
  }
}
template <class T>
TSLL<T>::TSLL(const TSLL& other) : _head(nullptr), _tail(nullptr), _size(0) {
  TNode<T>* current = other._head;
  while (current != nullptr) {
    push_back(current->data);
    current = current->next;
  }
}
template <class T>
TSLL<T>::TSLL(TSLL&& other) noexcept
    : _head(other._head), _tail(other._tail), _size(other._size) {
  other._head = nullptr;
  other._tail = nullptr;
  other._size = 0;
}
template <class T>
TSLL<T>::~TSLL() {
  TNode<T>* current = _head;
  while (current != nullptr) {
    TNode<T>* next = current->next;
    delete current;
    current = next;
  }
}

template <class T>
inline size_t TSLL<T>::size() const noexcept {
  return _size;
}
template <class T>
inline TNode<T>* TSLL<T>::head() const noexcept {
  return _head;
}
template <class T>
inline TNode<T>* TSLL<T>::tail() const noexcept {
  return _tail;
}
template <class T>
inline bool TSLL<T>::is_empty() const noexcept {
  return _size == 0;
}

template <class T>
TSLL<T>& TSLL<T>::operator=(const TSLL& other) {
  if (this != &other) {
    while (!is_empty()) {
      pop_front();
    }
    TNode<T>* current = other._head;
    while (current != nullptr) {
      push_back(current->data);
      current = current->next;
    }
  }
  return *this;
}
template <class T>
TSLL<T>& TSLL<T>::operator=(TSLL&& other) noexcept {
  if (this != &other) {
    while (!is_empty()) {
      pop_front();
    }
    _head = other._head;
    _tail = other._tail;
    _size = other._size;
    other._head = nullptr;
    other._tail = nullptr;
    other._size = 0;
  }
  return *this;
}

template <class T>
void TSLL<T>::push_front(const T& value) noexcept {
  TNode<T>* new_node = new TNode<T>(value, _head);
  _head = new_node;
  if (_tail == nullptr) {
    _tail = _head;
  }
  ++_size;
}

template <class T>
void TSLL<T>::push_back(const T& value) noexcept {
  TNode<T>* new_node = new TNode<T>(value);
  if (is_empty()) {
    _head = new_node;
    _tail = new_node;
  } else {
    _tail->next = new_node;
    _tail = new_node;
  }
  ++_size;
}

template <class T>
TNode<T>* TSLL<T>::insert(const T& value, size_t pos) {
  if (pos > _size) {
    throw std::out_of_range("ERROR: Position out of range!");
  }
  if (pos == 0) {
    push_front(value);
    return _head;
  }
  if (pos == _size) {
    push_back(value);
    return _tail;
  }
  TNode<T>* current = _head;
  for (size_t i = 0; i < pos - 1; ++i) {
    current = current->next;
  }
  return insert(value, current);
}
template <class T>
TNode<T>* TSLL<T>::insert(const T& value, TNode<T>* node_pos) {
  if (!is_containing_node(node_pos)) {
    throw std::logic_error("ERROR: TSLL doesn't contain this node!");
  }
  TNode<T>* new_node = new TNode<T>(value, node_pos->next);
  if (node_pos == _tail) {
    _tail = new_node;
  }
  node_pos->next = new_node;
  ++_size;
  return new_node;
}

template <class T>
T TSLL<T>::pop_front() {
  if (is_empty()) {
    throw std::underflow_error("ERROR: TSLL is empty!");
  }
  TNode<T>* temp = _head;
  T popped_data = temp->data;
  _head = _head->next;
  delete temp;
  --_size;
  if (is_empty()) {
    _tail = nullptr;
  }
  return popped_data;
}
template <class T>
T TSLL<T>::pop_back() {
  if (is_empty()) {
    throw std::underflow_error("ERROR: TSLL is empty!");
  }
  T popped_data = _tail->data;
  if (_head == _tail) {
    delete _head;
    _head = nullptr;
    _tail = nullptr;
  } else {
    TNode<T>* current = _head;
    while (current->next != _tail) {
      current = current->next;
    }
    delete _tail;
    _tail = current;
    _tail->next = nullptr;
  }
  --_size;
  return popped_data;
}
template <class T>
T TSLL<T>::erase(size_t pos) {
  if (pos >= _size) {
    throw std::out_of_range("ERROR: Position out of range!");
  }
  if (pos == 0) {
    return pop_front();
  }
  if (pos == _size - 1) {
    return pop_back();
  }
  TNode<T>* prev = _head;
  for (size_t i = 0; i < pos - 1; ++i) {
    prev = prev->next;
  }
  TNode<T>* target = prev->next;
  T removed_data = target->data;
  prev->next = target->next;
  delete target;
  --_size;
  return removed_data;
}

template <class T>
TNode<T>* TSLL<T>::find(const T& value) const noexcept {
  TNode<T>* current = _head;
  while (current != nullptr) {
    if (current->data == value) {
      return current;
    }
    current = current->next;
  }
  return nullptr;
}

template <class T>
bool TSLL<T>::operator==(const TSLL& other) const noexcept {
  if (_size != other._size) {
    return false;
  }
  TNode<T>* curr1 = _head;
  TNode<T>* curr2 = other._head;
  while (curr1 != nullptr) {
    if (curr1->data != curr2->data) return false;
    curr1 = curr1->next;
    curr2 = curr2->next;
  }
  return true;
}
template <class T>
bool TSLL<T>::operator!=(const TSLL& other) const noexcept {
  return !(*this == other);
}

template <class T>
bool TSLL<T>::is_containing_node(TNode<T>* node_ptr) const noexcept {
  if (node_ptr == nullptr) return false;
  TNode<T>* current = _head;
  while (current != nullptr) {
    if (current == node_ptr) {
      return true;
    }
    current = current->next;
  }
  return false;
}

template <class T>
typename TSLL<T>::iterator TSLL<T>::begin() noexcept {
  return iterator(_head);
}
template <class T>
typename TSLL<T>::iterator TSLL<T>::end() noexcept {
  return _tail != nullptr ? iterator(_tail->next) : iterator(nullptr);
}
template <class T>
typename TSLL<T>::const_iterator TSLL<T>::begin() const noexcept {
  return const_iterator(_head);
}
template <class T>
typename TSLL<T>::const_iterator TSLL<T>::end() const noexcept {
  return _tail != nullptr ? const_iterator(_tail->next)
                          : const_iterator(nullptr);
}
template <class T>
typename TSLL<T>::const_iterator TSLL<T>::cbegin() const noexcept {
  return const_iterator(_head);
}
template <class T>
typename TSLL<T>::const_iterator TSLL<T>::cend() const noexcept {
  return _tail != nullptr ? const_iterator(_tail->next)
                          : const_iterator(nullptr);
}

#endif  // LIB_SINGLY_LINKED_LIST_SINGLY_LINKED_LIST_H_
