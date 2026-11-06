#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int main() {
  // Using getenv() to return a pointer containing the string 
  // value of some envoirment variable (in our case, "USERNAME") 
  // which would be the current logged in user of the enoirment.
  char *username = getenv("USERNAME");

  // Here we use ifstream to get a file in read-mode that 
  // got the name matcheing our defined string variable "filename".
  string filename = "tmp/run_count.txt";
  ifstream inputFile(filename);

  // defining the varialbe used to keep count of the amount of runs. 
  size_t run_count = 0;

  // These next 3 lines basically checks if the inputFile already
  // exists and has been opened. If so, we go into the
  // conditional statement and read its data into our counter
  // variable "run_count". After that we close the file. 
  if (inputFile.is_open()) {
      inputFile >> run_count;
      inputFile.close();
  }

  if (run_count < 5) {
    
    // Here we use ofstream to get a file in write-mode that 
    // got the name matching our defined string variable "filename".
    ofstream outputFile(filename, ofstream::trunc);

    if (run_count == 1) cout << "Hello " << username << endl;
    else if (run_count == 2) cout << "Hi " << username << endl;
    else if (run_count == 3) cout << "Dear " << username << ", I'm glad to see you" << endl;

    // Since we use ofstream::trunc as a second parameter of the outputFile
    // variable, we will now overwrite everything that was previously in 
    // the outputFile with run_count + 1. This is how we keep track of how
    // many times the program has been run and how we increment the variable
    // as the amount of times we run the program grows.
    outputFile << run_count + 1;
  }
  return 0;
}
