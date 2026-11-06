#include "Stacks.h"
#include <iostream>
#include <sstream>
#include <vector>

using namespace std;

int main() {

  Stack_Int vector_1;
  int return_last_element;
  bool top_success;


  cout << vector_1.is_empty() << endl; // true

  cout << vector_1.top(top_success) << endl; // 0
  cout << top_success << endl; // false

  cout << vector_1.pop(return_last_element) << endl; // false
  cout << return_last_element << endl; // 0

  vector_1.push(1);
  vector_1.push(-12);
  vector_1.push(432);
  vector_1.push(9);
  vector_1.push(0);

  cout << vector_1.is_empty() << endl; // no
  cout << vector_1.size() << endl; // 5

  cout << vector_1.top(top_success) << endl; // 0
  cout << top_success << endl; // true

  // remove last element 
  cout << "pop" << vector_1.pop() << endl; // true

  cout << "top" << vector_1.top(top_success) << endl; // 9

  cout << vector_1.to_string() << endl;

  cout << "pop" << vector_1.pop(return_last_element) << endl; // 1
  cout << "pop succ" << return_last_element << endl; // 9

  cout << vector_1.to_string() << endl;


  cout << vector_1.top(top_success) << endl << endl << endl; // 432

  cout << endl << endl << endl << endl << endl;

  Stack_Int vector_2;

  Stack_Int empty_vector;

  vector_2.push(1);
  vector_2.push(2);
  vector_2.push(3);
  vector_2.push(4);
  vector_2.push(5);
  vector_2.push(6);
  vector_2.push(7);
  vector_2.push(8);
  vector_2.push(9);
  vector_2.push(10);

  cout << vector_2.to_string() << endl;

  int val;
  cout << "SUCCESS: " << vector_2.pop(val) << endl;
  cout << "VAL: " << val << endl;


  cout << endl << vector_2.to_string();

  cout << endl << endl << endl << endl << endl;


  Stack_String string_v;

  string_v.push("ett");
  string_v.push("tva");
  string_v.push("tre");
  string_v.push("fyra");
  string_v.push("fem");
  string_v.push("sex");
  string_v.push("sju");
  string_v.push("atta");
  string_v.push("nio");
  string_v.push("tio");

  cout << string_v.to_string() << endl;


  return 0;
}