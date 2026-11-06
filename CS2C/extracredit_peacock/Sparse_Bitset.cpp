// Student ID: 20556164

#include "Sparse_Bitset.h"
#include <iostream>

bool Sparse_Bitset::get(size_t n) {
  // if the value at '_starts[n]', which is suppossed to be
  // a value small enough so that we can index the '_loopbacks' 
  // vector using it, exceeds the size of the vector itself,
  // we instantly return 0 since the bit we are trying to get
  // is unset
  if (_starts[n] > _loopbacks.size()) return 0;

  size_t loopback_index = _starts[n];

  // if we have a valid loopback, the value at 
  // '_loopbacks[loopback_index]' should be equal to the
  // value we are trying to find. In that case, we return
  // 1. In all other cases, we return 0.
  return (_loopbacks[loopback_index] == n) ? 1 : 0;
}

bool Sparse_Bitset::add(size_t n) {
  // the next if-statement check whether the bit desired
  // to add to the bitset already exists or not. we only
  // want to add the bit if it doesn't already exist.
  if (!get(n)) {
    // add the new bit at the end of the '_loopbacks' 
    // vector. In this way, we can easily get the index
    // of the newly inserted bit.
    _loopbacks.push_back(n);
    size_t new_bit_index = _loopbacks.size() - 1;
    // the index to the newly inserted bit should be contained
    // within the '_starts' bitset at the index equal to the
    // value of the bit we are insert itself.
    _starts[n] = new_bit_index;
  }

  // we then return the value of the previous bit in the
  // vector.
  return (_loopbacks[_loopbacks.size() - 1]);
}

bool Sparse_Bitset::del(size_t n) {
  // since this method always will return the previous value
  // of bit 'n' (whether it is set or not), we start by
  // getting the value before we delete it fully.
  bool old_value = get(n);

  // if the old value actually is set, then we proceed to
  // delete or unset the bit.
  if (old_value) {
    size_t loopback_index = _starts[n];
    size_t last_loopback_index = _loopbacks.size() - 1;

    // store the last elemnent in the vector. 
    size_t last_loopback_value = _loopbacks[last_loopback_index];
    // overwrite the loopback value for the bit we want 
    // to delete with the loopback value of the last bit. This 
    // effectively "moves" the last bit's loopback value to the 
    // position of the bit we want to delete.
    _loopbacks[loopback_index] = last_loopback_value;
    // after moving the loopback value, we're updating the 
    // '_starts' array to reflect this change. We're making 
    // sure that the '_starts' array correctly points to the 
    // new position of the loopback value for the last bit 
    // that was moved.
    _starts[last_loopback_value] = loopback_index;
    // we're removing the last element from the '_loopbacks' vector. 
    // Since the loopback value for the bit we wanted to delete 
    // has been moved to its position, we can safely remove the 
    // last element without losing any information.
    _loopbacks.pop_back(); 
  }
  return old_value; 
}

void Sparse_Bitset::clear() {
  if (!_loopbacks.empty()) {
    _loopbacks.clear();
  }
}
