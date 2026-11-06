#include <iostream>
#include <sstream>
#include <vector>
#include "Pet.h"

using namespace std;

size_t Pet::_population = 0;

Pet::Pet(string name, long id, int num_limbs) {
  ++_population;
  _name = name;
  _id = id;
  _num_limbs = num_limbs;
}

Pet::~Pet() {
  --_population;
}

string Pet::get_name() const { 
  return _name; 
}

long Pet::get_id() const {
  return _id;
}

int Pet::get_num_limbs() const {
  return _num_limbs;
}

bool Pet::set_name(string name) {
  if (name == "") return false;
  _name = name;
  return true;
}

bool Pet::set_id(long id) {
  if (id < 0) return false;
  _id = id;
  return true;
}

bool Pet::set_num_limbs(int num_limbs) {
  if (num_limbs < 0) return false;
  _num_limbs = num_limbs;
  return true;
}

string Pet::to_string() const {
  string repr = "(Name: " + _name + ", ID: " + std::to_string(_id) + ", Limb Count: " + std::to_string(_num_limbs) + ")";
  return repr;
}

// Fill in the supplied pets vector with n pets whose
// properties are chosen randomly.
// Don't mess with this method more than necessary.
void Pet::get_n_pets(size_t n, std::vector<Pet>& pets, int name_len) {
  pets.resize(n);
  long prev_id = 0;
  for (size_t i = 0; i < n; ++i) {
    long id = prev_id + 1 + rand() % 10;
    pets[i].set_id(id);
    pets[i].set_num_limbs(rand() % 9); // up to arachnids
    pets[i].set_name(make_a_name(name_len));
    prev_id = id;
  }
}

string Pet::make_a_name(int len) {
  if (len == 0) return "";
  string vowels = "aeiou";
  string constants = "bcdfghjklmnpqrstvwxyz";
  string name;
  bool vowel = false; bool constant = false;

  if (rand() % 2 == 0) {
    name = constants[rand() % constants.length()];
    constant = true;
  } else if (vowel == false && constant == false) {
    name = vowels[rand() % vowels.length()];
    vowel = true;
  }

  for (int i = 1; i <= len - 1; ++i) {
    if (vowel) {
      name += constants[rand() % constants.length()];
      vowel = false; constant = true;
    }
    else if (constant) {
      name += vowels[rand() % vowels.length()];
      vowel = true; constant = false;
    }
  }
  return name;
}

// Optional EC points
// Global helpers
bool operator==(const Pet& pet1, const Pet& pet2) {
  if (pet1.get_name() == pet2.get_name()) {
    if (pet1.get_id() == pet2.get_id()) {
      if (pet1.get_num_limbs() == pet2.get_num_limbs()) {
        return true;
      }
    }
  }
  return false;
}

bool operator!=(const Pet& pet1, const Pet& pet2) {
  return !(pet1 == pet2);
}

ostream& operator<<(ostream& os, const Pet& pet) {
  os << pet.to_string();
  return os;
}