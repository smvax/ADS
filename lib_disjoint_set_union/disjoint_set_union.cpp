// Copyright 2026 smvax

#include <utility>
#include "../lib_disjoint_set_union/disjoint_set_union.h"

DSU::DSU(size_t size) {
  if (size == 0) {
    throw std::logic_error("ERROR: DSU size can't be 0!");
  }
  _size = size;
  _data = new size_t[size];
  _ranks = new size_t[size]();
  for (size_t i = 0; i < size; ++i) {
    _data[i] = i;
  }
}

DSU::~DSU() {
  delete[] _data;
  delete[] _ranks;
}

size_t DSU::find(size_t element) {
  if (element == _data[element]) {
    return element;
  } else {
    return _data[element] = find(_data[element]);
  }
}

void DSU::joint(size_t x, size_t y) {
  size_t xp = find(x);
  size_t yp = find(y);
  if (xp == yp) {
    return;
  }
  if (_ranks[xp] < _ranks[yp]) {
    std::swap(xp, yp);
  }
  _data[yp] = xp;
  if (_ranks[xp] == _ranks[yp]) {
    _ranks[xp]++;
  }
}
