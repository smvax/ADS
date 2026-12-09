// Copyright 2026 smvax

#ifndef LIB_DISJOINT_SET_UNION_DISJOINT_SET_UNION_H_
#define LIB_DISJOINT_SET_UNION_DISJOINT_SET_UNION_H_

#include <stdexcept>

class DSU {
  size_t _size;
  size_t* _data;
  size_t* _ranks;

 public:
  DSU() = delete;
  explicit DSU(size_t);
  ~DSU();

  inline size_t get_size();
  inline size_t* get_ranks();

  size_t find(size_t);
  void joint(size_t, size_t);
};

inline size_t DSU::get_size() {
    return _size;
}
inline size_t* DSU::get_ranks() {
    return _ranks;
}

#endif  // LIB_DISJOINT_SET_UNION_DISJOINT_SET_UNION_H_
