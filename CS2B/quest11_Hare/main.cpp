#include "Hanoi.cpp"
#include <iostream>

int main() {
  Hanoi hanoi = Hanoi();
  cout << hanoi.solve(20, 1, 3, 2);
  return 0;
}