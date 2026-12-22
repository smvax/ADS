// Copyright 2026 smvax

#ifndef LIB_VECTOR_MEMDATA_H_
#define LIB_VECTOR_MEMDATA_H_

#include <cstdlib>
#include <ctime>
#include <initializer_list>
#include <iostream>
#include <sstream>
#include <string>
#include <random>
#include <utility>

#define MEM_STEP 15

template <typename T>
class TVector;

template <typename T>
class TMemData {
  T* _data;
  size_t _size;
  size_t _capacity;

 public:
  explicit TMemData(size_t size = 0);
  TMemData(std::initializer_list<T>);
  TMemData(const T*, size_t);
  TMemData(const TMemData&);
  TMemData(TMemData&&) noexcept;
  ~TMemData();

  inline bool is_empty() const noexcept;

  inline size_t get_size() const noexcept;
  inline size_t get_capacity() const noexcept;
  inline const T* const get_data_const() const noexcept;
  inline T* const
  get_data_changeable() noexcept;

  void set_memory(size_t size) noexcept;
  void reset_memory(size_t size, size_t start_index = 0);
  void clear_memory() noexcept;
  inline void set_size(size_t size);

  TMemData& operator=(const TMemData&) noexcept;
  TMemData& operator=(TMemData&&) noexcept;
  bool operator==(const TMemData&) const noexcept;

  template <typename T>
  friend void quick_sort(TMemData<T>& md);
  template <typename T>
  friend void shuffle(TMemData<T>&);

  friend class TVector<T>;

 private:
  inline bool is_full() const noexcept;
};

template <typename T>
inline bool TMemData<T>::is_empty() const noexcept {
  return (_size == 0);
}
template <typename T>
inline size_t TMemData<T>::get_size() const noexcept {
  return _size;
}
template <typename T>
inline size_t TMemData<T>::get_capacity() const noexcept {
  return _capacity;
}
template <typename T>
inline const T* const TMemData<T>::get_data_const()
    const noexcept {
  return _data;
}
template <typename T>
inline T* const TMemData<T>::get_data_changeable() noexcept {
  return _data;
}
template <typename T>
inline void TMemData<T>::set_size(size_t size) {
  if (size > _capacity) {
    throw std::invalid_argument(
        "ERROR: Size is bigger than capacity!");
  } else {
    _size = size;
  }
}
template <typename T>
inline bool TMemData<T>::is_full() const noexcept {
  return (_size >= _capacity);
}

inline int calculate_capacity(size_t);
template <typename T>
void quick_sort_recursive(T* data, int left, int right);
template <typename T>
int partition(T* data, int left, int right);

// REALISATION:
inline int calculate_capacity(size_t size) {
  size_t new_capacity = size / MEM_STEP;
  return (new_capacity + 1) * MEM_STEP;
}

template <typename T>
TMemData<T>::TMemData(size_t size) {
  _data = nullptr;
  set_memory(size);
  _size = 0;
}
template <typename T>
TMemData<T>::TMemData(
    std::initializer_list<T> list) {
  _data = nullptr;
  set_memory(list.size());
  for (size_t i = 0; i < _size; i++) {
    _data[i] = *(list.begin() + i);
  }
}
template <typename T>
TMemData<T>::TMemData(const T* array, size_t size) {
  _size = size;
  _data = nullptr;
  set_memory(_size);
  for (size_t i = 0; i < _size; i++) {
    _data[i] = array[i];
  }
}
template <typename T>
TMemData<T>::TMemData(const TMemData& other) {
  _size = other._size;
  _data = nullptr;
  set_memory(_size);
  for (size_t i = 0; i < _size; i++) {
    _data[i] = other._data[i];
  }
}
template <typename T>
TMemData<T>::TMemData(TMemData&& other) noexcept {
  _size = other._size;
  _capacity = other._capacity;
  _data = other._data;
  other._size = 0;
  other._capacity = 0;
  other._data = nullptr;
}
template <typename T>
TMemData<T>::~TMemData() {
  if (_data) {
    delete[] _data;
  }
}

template <typename T>
void TMemData<T>::set_memory(size_t size) noexcept {
  _size = size;
  _capacity = calculate_capacity(size);
  if (_data) {
    delete[] _data;
  }
  _data = new T[_capacity];
}
template <typename T>
void TMemData<T>::reset_memory(
    size_t size, size_t start_index) {
  if (start_index >= size) {
    throw std::invalid_argument(
        "ERROR: Can't reset memory! start_index >= size");
  }
  size_t new_capacity = calculate_capacity(size);
  size_t old_capacity = _capacity;
  size_t copy_size = _size;
  _size = size;
  if (old_capacity == new_capacity) {
    if (start_index == 0) {
      return;
    }
    T* temp = new T[start_index];
    for (size_t i = 0; i < start_index; i++) {
      temp[i] = _data[i];
    }
    for (size_t i = 0; i < copy_size; i++) {
      if (i + start_index < old_capacity) {
        _data[i] = _data[(i + start_index)];
      } else {
        _data[i] = temp[(i + start_index) % old_capacity];
      }
    }
    return;
  }
  _capacity = new_capacity;
  T* temp = new T[_capacity];
  for (size_t i = 0; i < copy_size; i++) {
    if (i >= _size) {
      break;
    }
    temp[i] = _data[(i + start_index) % old_capacity];
  }
  delete[] _data;
  _data = temp;
}
template <typename T>
void TMemData<T>::clear_memory() noexcept {
  set_memory(0);
}

template <typename T>
TMemData<T>& TMemData<T>::operator=(
    const TMemData& other) noexcept {
  if (this != &other) {
    _size = other._size;
    _capacity = other._capacity;
    if (_data) {
      delete[] _data;
    }
    _data = new T[_capacity];
    for (size_t i = 0; i < _size; i++) {
      _data[i] = other._data[i];
    }
  }
  return *this;
}
template <typename T>
TMemData<T>& TMemData<T>::operator=(
    TMemData&& other) noexcept {
  if (this != &other) {
    _size = other._size;
    _capacity = other._capacity;
    delete[] _data;
    _data = other._data;
  }
  other._size = 0;
  other._capacity = 0;
  other._data = nullptr;
  return *this;
}
template <typename T>
bool TMemData<T>::operator==(
    const TMemData& other) const noexcept {
  if (_size != other._size) {
    return false;
  } else if (_data == other._data) {
    return true;
  } else if (_size == 0) {
    return true;
  } else {
    for (size_t i = 0; i < _size; i++) {
      if (_data[i] != other._data[i]) {
        return false;
      }
    }
    return true;
  }
}

template <typename T>
void quick_sort(TMemData<T>& md) {
  if (md._size <= 1) {
    return;
  }
  quick_sort_recursive(md._data, 0, md._size - 1);
}
template <typename T>
void shuffle(TMemData<T>& md) {
  if (md._size <= 1) {
    return;
  }
  static std::random_device rd;
  static std::mt19937 gen(rd());
  for (size_t i = md._size - 1; i > 0; i--) {
    std::uniform_int_distribution<size_t> dist(0, i);
    size_t j = dist(gen);
    std::swap(md._data[i], md._data[j]);
  }
}

template <typename T>
int partition(T* data, int left, int right) {
  T pivot = data[(left + right) / 2];
  int i = left;
  int j = right;
  while (i <= j) {
    while (data[i] < pivot) i++;
    while (data[j] > pivot) j--;
    if (i <= j) {
      std::swap(data[i], data[j]);
      i++;
      j--;
    }
  }
  return i;
}
template <typename T>
void quick_sort_recursive(T* data, int left, int right) {
  if (left < right) {
    int pivot_index = partition(data, left, right);
    quick_sort_recursive(data, left, pivot_index - 1);
    quick_sort_recursive(data, pivot_index, right);
  }
}

#endif  // LIB_VECTOR_MEMDATA_H_
