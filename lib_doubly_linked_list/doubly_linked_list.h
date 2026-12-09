// Copyright 2026 smvax

#ifndef LIB_DOUBLY_LINKED_LIST_DOUBLY_LINKED_LIST_H_
#define LIB_DOUBLY_LINKED_LIST_DOUBLY_LINKED_LIST_H_

#include <iostream>
#include <stdexcept>
#include <utility>

template <class T>
struct TNode {
  T data;
  TNode* next;
  TNode* prev;

  explicit TNode(const T& val, TNode<T>* next_node = nullptr,
                 TNode<T>* prev_node = nullptr);
  TNode(const TNode<T>&) = default;
  TNode(TNode<T>&&) = default;

  T get_data() const noexcept;
  TNode<T>* get_next() const noexcept;
};

template <class T>
TNode<T>::TNode(const T& val, TNode<T>* next_node, TNode<T>* prev_node) {
  data = val;
  next = next_node;
  prev = prev_node;
}
template <class T>
T TNode<T>::get_data() const noexcept {
  return data;
}
template <class T>
TNode<T>* TNode<T>::get_next() const noexcept {
  return next;
}

template <class T>
class TDoublyLinkedList {
  TNode<T>* _head;
  TNode<T>* _tail;
  size_t _size;

 public:
  TDoublyLinkedList();
  ~TDoublyLinkedList();

  inline size_t get_size() const noexcept;
  inline bool is_empty() const noexcept;

  TNode<T>* push_front(const T&) noexcept;
  TNode<T>* push_back(const T&) noexcept;
  TNode<T>* insert(const T&, size_t);
  TNode<T>* insert(const T&, TNode<T>*);

  T pop_front();
  T pop_back();
  T erase(size_t);
  T erase(TNode<T>*);

  TNode<T>* find(const T&) const noexcept;

  template <class Type>
  class Iterator {
    Type* _current;

   public:
    explicit Iterator(Type* current = nullptr) : _current(current) {}
    Iterator(const Iterator& other) : _current(other._current) {}

    Iterator<Type>& operator++() {
      if (_current) {
        _current = _current->next;
      }
      return (*this);
    }
    Iterator<Type> operator++(int) {
      Iterator<Type> tmp = (*this);
      ++(*this);
      return tmp;
    }
    Iterator<Type>& operator--() {
      if (_current) {
        _current = _current->prev;
      }
      return (*this);
    }
    Iterator<Type> operator--(int) {
      Iterator<Type> tmp = (*this);
      --(*this);
      return tmp;
    }

    //T& operator*() {
    //    return (_current->_data);
    //}
    const T& operator*() const {
        return _current->data;
    }
    //сделать красивый способ без const 
    Type* operator->() {
        return _current;
    }

    Iterator<Type>& operator=(const Iterator<Type>& other) {
      _current = other._current;
      return (*this);
    }

    Iterator<Type>& operator+=(size_t offset) {
      for (size_t i = 0; i < offset && _current; ++i) {
        _current = _current->next;
      }
      return (*this);
    }
    Iterator<Type> operator+(size_t offset) {
      Iterator<Type> tmp(_current);
      tmp += offset;
      return tmp;
    }

    Iterator<Type>& operator-=(size_t offset) {
      for (size_t i = 0; i < offset && _current; ++i) {
        _current = _current->prev;
      }
      return (*this);
    }
    Iterator<Type> operator-(size_t offset) {
      Iterator<Type> tmp(_current);
      tmp -= offset;
      return tmp;
    }

    bool operator==(const Iterator<Type>& it) const noexcept {
      return (_current == it._current);
    }
    bool operator!=(const Iterator<Type>& it) const noexcept {
      return !((*this) == it);
    }
  };

  typedef Iterator<TNode<T>> iterator;
  typedef Iterator<const TNode<T>> const_iterator;

  inline iterator begin() noexcept {
    return iterator(_head);
  }
  inline iterator end() noexcept {
    return iterator(nullptr);
  }

  inline const_iterator begin() const noexcept {
      return const_iterator(_head);
  }
  inline const_iterator end() const noexcept {
      return const_iterator(nullptr);
  }
  inline const_iterator cbegin() const noexcept {
      return const_iterator(_head);
  }
  inline const_iterator cend() const noexcept {
      return const_iterator(nullptr);
  }

 private:
  bool is_containing_node(TNode<T>*) const noexcept;
};

template <typename T>
TDoublyLinkedList<T>::TDoublyLinkedList() {
  _head = nullptr;
  _tail = nullptr;
  _size = 0;
}
template <typename T>
TDoublyLinkedList<T>::~TDoublyLinkedList() {
  TNode<T>* current = _head;
  while (current != nullptr) {
    TNode<T>* next = current->next;
    delete current;
    current = next;
  }
}

template <class T>
inline size_t TDoublyLinkedList<T>::get_size() const noexcept {
  return _size;
}
template <class T>
inline bool TDoublyLinkedList<T>::is_empty() const noexcept {
  return _size == 0;
}

template <typename T>
TNode<T>* TDoublyLinkedList<T>::push_front(const T& data) noexcept {
  TNode<T>* tmp = new TNode<T>(data, _head, nullptr);
  if (is_empty()) {
    _tail = tmp;
  } else {
    _head->prev = tmp;
  }
  _head = tmp;
  _size++;
  return _head;
}
template <typename T>
TNode<T>* TDoublyLinkedList<T>::push_back(const T& data) noexcept {
  TNode<T>* tmp = new TNode<T>(data, nullptr, _tail);
  if (is_empty()) {
    _head = tmp;
  } else {
    _tail->next = tmp;
  }
  _tail = tmp;
  _size++;
  return _tail;
}
template <typename T>
TNode<T>* TDoublyLinkedList<T>::insert(const T& data_n, size_t pos) {
  if (pos > _size) {
    throw std::out_of_range("ERROR: Position out of range!");
  }
  if (pos == 0) {
    return push_front(data_n);
  }
  if (pos == _size) {
    return push_back(data_n);
  }
  TNode<T>* next_n;
  if (pos < _size / 2) {
    next_n = _head;
    for (size_t i = 0; i < pos; ++i) {
      next_n = next_n->next;
    }
  } else {
    next_n = _tail;
    for (size_t i = _size - 1; i > pos; --i) {
      next_n = next_n->prev;
    }
  }
  TNode<T>* new_node = new TNode<T>(data_n, next_n, next_n->prev);
  (next_n->prev)->next = new_node;
  next_n->prev = new_node;
  _size++;
  return new_node;
}
template <typename T>
TNode<T>* TDoublyLinkedList<T>::insert(const T& data, TNode<T>* node_pos) {
  if (!is_containing_node(node_pos)) {
    throw std::logic_error("ERROR: DLL doesn't contain this node!");
  }
  TNode<T>* new_node = new TNode<T>(data, node_pos->next, node_pos);
  if (node_pos == _tail) {
    _tail = new_node;
  } else {
    (node_pos->next)->prev = new_node;
  }
  node_pos->next = new_node;
  _size++;
  return new_node;
}

template <typename T>
T TDoublyLinkedList<T>::pop_front() {
  if (is_empty()) {
    throw std::logic_error("ERROR: DLL is empty. Can't pop_front!");
  }
  TNode<T>* tmp_to_del = _head;
  T val = tmp_to_del->data;
  _head = _head->next;
  if (_head == nullptr) {
    _tail = nullptr;
  } else {
    _head->prev = nullptr;
  }
  delete tmp_to_del;
  _size--;
  return val;
}
template <typename T>
T TDoublyLinkedList<T>::pop_back() {
  if (is_empty()) throw std::logic_error("ERROR: DLL is empty. Can't pop_back!");
  TNode<T>* tmp_to_del = _tail;
  T res = tmp_to_del->data;
  _tail = _tail->prev;
  if (_tail == nullptr) {
    _head = nullptr;
  } else {
    _tail->next = nullptr;
  }
  delete tmp_to_del;
  _size--;
  return res;
}
template <typename T>
T TDoublyLinkedList<T>::erase(size_t pos) {
  if (pos >= _size || is_empty()) {
    throw std::out_of_range("ERROR: Position out of range!");
  }
  if (pos == 0) {
    return pop_front();
  }
  if (pos == _size - 1) {
    return pop_back();
  }
  TNode<T>* tmp_to_del;
  if (pos < _size / 2) {
    tmp_to_del = _head;
    for (size_t i = 0; i < pos; ++i) {
      tmp_to_del = tmp_to_del->next;
    }
  } else {
    tmp_to_del = _tail;
    for (size_t i = _size - 1; i > pos; --i) {
      tmp_to_del = tmp_to_del->prev;
    }
  }
  T val = tmp_to_del->data;
  (tmp_to_del->prev)->next = tmp_to_del->next;
  (tmp_to_del->next)->prev = tmp_to_del->prev;
  delete tmp_to_del;
  _size--;
  return val;
}
template <typename T>
T TDoublyLinkedList<T>::erase(TNode<T>* node_pos) {
  if (!is_containing_node(node_pos)) {
    throw std::logic_error("ERROR: DLL doesn't contain this node");
  }
  if (node_pos == _head) {
    return pop_front();
  }
  if (node_pos == _tail) {
    return pop_back();
  }
  T val = node_pos->data;
  (node_pos->prev)->next = node_pos->next;
  (node_pos->next)->prev = node_pos->prev;
  delete node_pos;
  _size--;
  return val;
}
template <typename T>
TNode<T>* TDoublyLinkedList<T>::find(const T& val) const noexcept {
  TNode<T>* tmp = _head;
  while (tmp != nullptr) {
    if (tmp->data == val) {
      return tmp;
    }
    tmp = tmp->next;
  }
  return nullptr;
}

template <class T>
bool TDoublyLinkedList<T>::is_containing_node(TNode<T>* node) const noexcept {
  if (is_empty() || node == nullptr) {
    return false;
  }
  TNode<T>* tmp = _head;
  while (tmp != nullptr) {
    if (tmp == node) {
      return true;
    }
    tmp = tmp->next;
  }
  return false;
}

#endif  // LIB_DOUBLY_LINKED_LIST_DOUBLY_LINKED_LIST_H_
