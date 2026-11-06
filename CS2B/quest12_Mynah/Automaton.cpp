// Student ID: 20556164

#include "Automaton.h"
#include <sstream>
#include <iostream>
#include <bitset>

using namespace std;

Automaton::Automaton(size_t num_parents, size_t rule) {
  _num_parents = num_parents;
  _rules.resize(pow_2(num_parents));
  _extreme_bit = 0;

  if (num_parents > MAX_PARENTS || set_rule(rule) == false) {
    _is_valid = false;
    return;
  }
}

bool Automaton::set_rule(size_t rule) {
  if (_num_parents > MAX_PARENTS) return false;
  if (rule >= pow_2(pow_2(_num_parents))) {
    return false;
  }
  else {
    // here we get a bitset that has the correct size requried
    // to hold our bits. "sizeof(rule)" returns the amount of 
    // bytes needed to represent the "rule" and multiplying it
    // by 8 gives us the required amount of bits.
    bitset<sizeof(rule) * 8> rule_binary(rule);

    // we iterate over the bitset from the most significat bit
    // at i = "rule_binary.size()" to the least significant
    // bit at i = 0.
    for (size_t i = 0; i < rule_binary.size(); ++i) {
      // we get the current bit in the bitset and then we
      // push back that bit into the "_rules" vector. 
      _rules[i] = rule_binary[i];
    }

    _is_valid = true;
    return true;
  }
}

bool Automaton::equals(const Automaton &that) {
  if (!_is_valid && !that._is_valid) return true;

  if (_is_valid && that._is_valid) {
    if (_num_parents == that._num_parents) {
      if (_extreme_bit == that._extreme_bit) {
        if (_rules == that._rules) return true;
      }
    }
  }

  return false;
}

bool Automaton::make_next_gen(const vector<int> &current_gen, vector<int> &next_gen) {
  next_gen.clear();

  if (!_is_valid || (current_gen.size() % 2 == 0 && current_gen.size() != 0)) return false;

  else if (current_gen.size() == 0) {
    next_gen = {1};
    return true;
  }

  else if (_num_parents == 1) {
    int rule_index = translate_n_bits_starting_at(current_gen, 0, _num_parents);
    next_gen.push_back(_rules[rule_index]);  
    _extreme_bit = (_extreme_bit == 0) ? _rules[0] : _rules[_rules.size() - 1]; 
    return true; 
  }

  else {
    vector<int> temp_vector;
    temp_vector.insert(temp_vector.begin(), _extreme_bit);
    temp_vector.insert(temp_vector.begin(), _extreme_bit);
    for (size_t i = 0; i < current_gen.size(); ++i) {
      temp_vector.push_back(current_gen[i]);
    }
    temp_vector.insert(temp_vector.end(), _extreme_bit);
    temp_vector.insert(temp_vector.end(), _extreme_bit);

    for (size_t i = 0; i < current_gen.size() + 2; ++i) {
      int rule_index = translate_n_bits_starting_at(temp_vector, i, _num_parents);
      next_gen.push_back(_rules[rule_index]);    
    }

    _extreme_bit = (_extreme_bit == 0) ? _rules[0] : _rules[_rules.size() - 1];
    return true;
  }
}


size_t Automaton::translate_n_bits_starting_at(const vector<int>& bits, size_t pos, size_t n) {
  if (pos + n > bits.size()) return (size_t)0; 

  size_t decimal = 0;

  for (size_t i = pos; i < pos + n; ++i) {
    // "decimal << 1" is basically the same as multiplying whatever "decimal" is 
    // times 2. This makes sense since we work in binary and shifting one bit to
    // the left in binary is equivalent to multiplication by two.
    //
    // " | bits[i]" if the current bit ("bits[i]") is equal to 1, we add 1 to 
    // whatever currently is stored in "decimal". Otherwise, we do nothing.
    decimal = (decimal << 1) | bits[i];
  }
  return decimal;
}

string Automaton::get_first_n_generations(size_t n, size_t width) {
  if (width % 2 == 0 || !_is_valid) return "";
  
  _extreme_bit = 0;
  std::stringstream repr;

  vector<int> current_gen = {};
  repr << "";

  for (size_t generation = 0; generation < n; ++generation) {
    vector<int> next_gen;
    make_next_gen(current_gen, next_gen);
    repr << generation_to_string(next_gen, width) << std::endl;
    current_gen = next_gen;
  } 

  return repr.str();
}
string Automaton::generation_to_string(const vector<int> &gen, size_t width) {
  if (width % 2 == 0 || !_is_valid || width == 0) return "";

  string repr;

  if (width < gen.size()) {
    // If width is smaller than the size of gen, return the center part
    size_t start = (gen.size() - width) / 2;
    size_t end = start + width;

    for (size_t i = start; i < end; ++i) repr += (gen[i] == 0) ? ' ' : '*';
  } 
  else {
    // Add left padding
    for (size_t i = 0; i < (width - gen.size()) / 2; ++i) {
      repr += (_extreme_bit == 0) ? ' ' : '*';
    }
    // Convert binary values to characters (' ' or '*') and append to repr
    for (int value : gen) {
      repr += (value == 0) ? ' ' : '*';
    }
    // Add right padding
    for (size_t i = 0; i < (width - gen.size()) / 2; ++i) {
      repr += (_extreme_bit == 0) ? ' ' : '*';
    }
  }

  return repr;
}

string Automaton::display(const vector<int> &gen) {
  std::stringstream repr;
  for (size_t i = 0; i < gen.size(); ++i) {
    repr << gen[i];
  }
  return repr.str();
}
 
string Automaton::display_rules(const vector<bool> &rules) {
  std::stringstream repr;
  repr << "[";
  for (size_t i = 0; i < rules.size(); ++i) {
    if (i == rules.size() - 1) repr << rules[i];
    else repr << rules[i] << ", ";
  }
  repr << "]";

  return repr.str();
}