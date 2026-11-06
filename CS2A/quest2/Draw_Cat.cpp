// Student ID: 20556164
//
// When this program is run it should print the following lines on the console:
// For reference, Schrodinger on the last output line starts at col 1.
//
// -------
// | /\_/\ |
// |( o o )|
// | > ^ < |
// -------
// Schrodinger
//

#include <iostream>
using namespace std;
void draw_cat() {
  cout << "  -------" << endl;
  cout << " | /\\_/\\ |" << endl << " |( o o )|" << endl << " | > ^ < |" << endl;
  cout << "  -------" << endl << "Schrodinger" << endl;
}
int main(int argc, const char * argv[]) {
  draw_cat();
 // I'll invoke your main()
  return 0;
}
