#include "String_List.h"
#include "String_List_Alternative.h"
#include <iostream>
#include <sstream>
#include <vector>

using namespace std;

int main() {
  String_List linked_list_1;

  linked_list_1.insert_at_current("1");
  linked_list_1.insert_at_current("2");
  linked_list_1.insert_at_current("3");
  linked_list_1.insert_at_current("4");
  linked_list_1.insert_at_current("5");
  linked_list_1.insert_at_current("6");
  linked_list_1.insert_at_current("7");
  linked_list_1.insert_at_current("8");
  linked_list_1.insert_at_current("9");
  linked_list_1.insert_at_current("10");
  linked_list_1.insert_at_current("11");
  linked_list_1.insert_at_current("12");
  linked_list_1.insert_at_current("13");
  linked_list_1.insert_at_current("14");
  linked_list_1.insert_at_current("15");
  linked_list_1.insert_at_current("16");
  linked_list_1.insert_at_current("17");
  linked_list_1.insert_at_current("18");
  linked_list_1.insert_at_current("19");
  linked_list_1.insert_at_current("20");

  linked_list_1.push_back("PUSHBACK");
  linked_list_1.push_front("PUSHFRONT");


  /*
  linked_list_1.insert_at_current("21");
  linked_list_1.insert_at_current("22");
  linked_list_1.insert_at_current("23");
  linked_list_1.insert_at_current("24");
  linked_list_1.insert_at_current("25");
  linked_list_1.insert_at_current("26");
  */

  cout << linked_list_1.get_current() << endl;
  cout << linked_list_1.to_string() << endl;
  cout << linked_list_1.get_current() << endl;
  cout << linked_list_1.get_size() << endl;

  /* CLEAR METHOD WORKS
  linked_list_1.clear();
  cout << linked_list_1.to_string() << endl;
  cout << linked_list_1.get_current() << endl;
  cout << linked_list_1.get_size() << endl;
  */

  /* FIND METHOD WORKS FOR LINEAR SEARCH 
  cout << "Calling finditem()" << endl;
  cout << linked_list_1.get_current() << endl;
  cout << linked_list_1.find_item("Theodor") << endl;
  cout << linked_list_1.get_current() << endl;
  */


  /* REMOVE METHOD WORKS
  linked_list_1.remove_at_current();
  cout << linked_list_1.to_string() << endl;
  cout << linked_list_1.get_current() << endl;
  cout << linked_list_1.get_size() << endl;
 */
  
  /* ADVANCE CURRENT METHOD WORKS 
  cout << endl << linked_list_1.get_current() << endl;
  linked_list_1.advance_current();
  cout << endl << linked_list_1.get_current() << endl;
  linked_list_1.advance_current();
  cout << endl << linked_list_1.get_current() << endl;
  linked_list_1.insert_at_current("Rikard");
  cout << linked_list_1.to_string() << endl;
  cout << linked_list_1.get_current() << endl;
  cout << linked_list_1.get_size() << endl;
  */

  /*
  cout << linked_list_1.get_size() << endl;

  linked_list_1.push_front("Eric");
  linked_list_1.push_back("Iurii");

  linked_list_1.insert_at_current("Ethan");
  linked_list_1.clear();
  cout << linked_list_1.to_string() << endl;
  */
}