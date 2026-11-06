#include "Pet.cpp"
#include "Pet_Store.cpp"

#include <iostream>
#include <sstream>
#include <vector>

int main() {
  Pet_Store store_1 = Pet_Store(20);
  store_1.populate_with_n_random_pets(28);
  store_1.to_string(0, 5);

  return 0;
}