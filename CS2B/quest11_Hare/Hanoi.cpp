// Student ID: 20556164

#include "Hanoi.h"
#include <iostream>
#include <vector>


std::string Hanoi::lookup_moves(int num_discs, int src, int dst) const {
  if (num_discs < 0 || src <= 0 || dst <= 0) {
    return "";
  }
  if (num_discs < static_cast<int>(_cache.size()) && src < static_cast<int>(_cache[num_discs].size()) && dst < static_cast<int>(_cache[num_discs][src].size())) {
    return _cache[num_discs][src][dst];
  }
  return ""; 
}

std::string Hanoi::get_moves(int num_discs, int src, int dst, int tmp) {
  std::string cached_moves = lookup_moves(num_discs, src, dst);
  if (cached_moves != "") {
    return cached_moves; 
  }

  if (num_discs == 0) {
    std::string move = "";
    _resize(num_discs, src, dst);
    _cache[0][src][dst] = move;
    return move;
  }

  if (num_discs == 1) {
    std::string move = std::to_string(src) + "->" + std::to_string(dst) + "\n";
    _resize(num_discs, src, dst);
    _cache[1][src][dst] = move;
    return move;
  }
  std::stringstream moves;

  moves << get_moves(num_discs - 1, src, tmp, dst);
  moves << std::to_string(src) + "->" + std::to_string(dst) + "\n";
  moves << get_moves(num_discs - 1, tmp, dst, src);
  
  _resize(num_discs, src, dst);
  _cache[num_discs][src][dst] = moves.str();

  _cache[num_discs - 1].clear();

  return moves.str();
}


std::string Hanoi::solve(int num_discs, int src, int dst, int tmp) {
  return "# Below, 'A->B' means 'move the top disc on pole A to pole B'\n" + get_moves(num_discs, src, dst, tmp);
}

void Hanoi::_resize(int num_discs, int src, int dst) {
  if (num_discs >= static_cast<int>(_cache.size())) {
    _cache.resize(num_discs + 1);
  }

  if (src >= static_cast<int>(_cache[num_discs].size())) {
    _cache[num_discs].resize(src + 1);
  }

  if (dst >= static_cast<int>(_cache[num_discs][src].size())) {
    _cache[num_discs][src].resize(dst + 1);
  }
}

void Hanoi::display() {
  std::cout << "Cache Contents:\n";

  for (size_t i = 0; i < _cache.size(); ++i) {
    for (size_t j = 0; j < _cache[i].size(); ++j) {
      for (size_t k = 0; k < _cache[i][j].size(); ++k) {
        std::cout << "Cache[" << i << "][" << j << "][" << k << "]: " << _cache[i][j][k] << "\n";
      }
    }
  }
}