// Student ID: 20556164

#include <sstream>
#include <vector>

#ifndef Hanoi_h
#define Hanoi_h

using namespace std;

class Hanoi {
  private:

  std::vector<std::vector<std::vector<std::string>>> _cache;

  string lookup_moves(int num_discs, int src, int dst) const;
  string get_moves(int num_discs, int src, int dst, int tmp);
  void _resize(int num_discs, int src, int dst);

  public:
  string solve(int num_discs, int src, int dst, int tmp);
  void display();
  friend class Tests; 
};
#endif