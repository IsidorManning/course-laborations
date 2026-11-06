#include "Sparse_Bitset.cpp"
#include <iostream>
#include <vector>

int main() {
  size_t *ptr = new size_t;
  Sparse_Bitset b1 = Sparse_Bitset(ptr);

  std::vector<size_t> starts = {3, 1118667930, 0, 1, 465696703, 2056024488, 2, 1755259597, 790112213, 902511795};
  std::vector<size_t> loopbacks = {2, 3, 6, 0};

  size_t bit_wanted = 0;

  bool gotten = b1.get(bit_wanted);

  std::cout << gotten;
  
  return 0;
}