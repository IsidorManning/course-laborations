// Student ID: 20556164

#include <vector>
#include <cstdlib>

#ifndef SPARSE_BITSET_H
#define SPARSE_BITSET_H

class Sparse_Bitset {
  private:
    size_t *_starts;
    std::vector<size_t> _loopbacks;
  
  public:
    Sparse_Bitset(size_t *ptr) : _starts(ptr) {}

    bool get(size_t n);
    bool add(size_t n);
    bool del(size_t n);
    void clear(); 

    friend class Tests;
};
#endif

