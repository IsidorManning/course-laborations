#include "Automaton.cpp"
#include <iostream>

int main() {
  Automaton automaton = Automaton(1, 0);
  std::cout << automaton.get_first_n_generations(0, 1);
  
  

  return 0;
}