// Student ID: 20556164

#include <sstream>
#include <iostream>

using namespace std;

class Hanoi {
  private:

  string get_moves(int num_discs, int src, int dst, int tmp);

  public:
  string solve(int num_discs, int src, int dst, int tmp);
  void display();
  friend class Tests; 
};

std::string Hanoi::get_moves(int num_discs, int src, int dst, int tmp) {
  std::string moves;

  if (num_discs == 0) {
    return "";
  }

  else if (num_discs == 1) {
    std::string move = std::to_string(src) + "->" + std::to_string(dst) + "\n";
    return move;
  }

  moves += get_moves(num_discs - 1, src, tmp, dst);
  moves += std::to_string(src) + "->" + std::to_string(dst) + "\n" ;
  moves += get_moves(num_discs - 1, tmp, dst, src);
  return moves;



}

std::string Hanoi::solve(int num_discs, int src, int dst, int tmp) {
  return "Below, 'A->B' means 'move the top disc on pole A to pole B'\n" + get_moves(num_discs, src, dst, tmp);
}

int main() {
  Hanoi hanoi = Hanoi();
  cout << hanoi.solve(12, 1, 3, 2);
  return 0;
}
