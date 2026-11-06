// Student ID: 20556164

#include <iostream>
#include <sstream>
using namespace std;

// Return a new string in which the letters (lowercase) a, e, i, o, and u
// have been replaced by the next vowel in the sequence aeiou. Replace u by a.
//
// Note that the string is passed in by reference. So the caller may not
// rely on the result being returned.
string rotate_vowels(string& s) {
  string rotated;
  for (size_t i = 0; i < s.length(); ++i) {
    char c = s[i];
    if (c == 'a') s[i] = 'e';
    else if (c == 'A') s[i] = 'E';
    else if (c == 'e') s[i] = 'i';
    else if (c == 'E') s[i] = 'I';
    else if (c == 'i') s[i] = 'o';
    else if (c == 'I') s[i] = 'O';
    else if (c == 'o') s[i] = 'u';
    else if (c == 'O') s[i] = 'U';
    else if (c == 'u') s[i] = 'a';
    else if (c == 'U') s[i] = 'A';
  }
  return s;
}

// Return a string in which all occurrences of s have been replaced by th
string lispify(string s) {
  /*
  for (size_t i = 0; i < s.length(); ++i) {
      char c = s[i];
      if (c == 's') {
          s[i] = 't';
          s.insert(i + 1, "h");
      }
      else if (c == 'S') {
          s[i] = 'T';
          s.insert(i + 1, "h");
      }
  }
  return s;
  */
  
  string lipsified;
  for (char c : s) {
    if (c == 's') lipsified += "th";
    else if (c == 'S') lipsified += "Th";
    else lipsified += c;
  }
  return lipsified;
 
}

// Enter the user-interaction loop as described earlier
void enter() {
  // 1
  cout << "What?" << endl;
  // 2
  while (true) {
    bool revert_needed = false;
    bool quit = false;
    // a
    string input;
    getline(cin, input);
    // b
    if (input == "") {
      cout << "What?" << endl;
      continue;
    }
    // c
    cout << "    " << input << endl << endl;
    // d
    for (char c : input) {
      if (c == '!') {
        cout << "OMG! You don't say!! " << input << "!!!!!" << endl;
        revert_needed = true;
        break;
      }
    }
    if (revert_needed) continue;
    // e
    string word;
    for (char c : input) {
      word += c;
      if (c == ' ') word = "";
      else if (word == "why" || word == "what") {
        cout << "I'm sorry, I don't like questions that contain what or why." << endl;
        revert_needed = true;
        break;
      }
    }
    if (revert_needed) continue;
    // f
    for (char c : input) {
      if (c == 's') {
        cout << "Interethting. When did you thtop thtopping your thibilanth?" << endl;
        cout << lispify(input) << "! Sheesh! Now what?" << endl;
        revert_needed = true;
        break;
      }
    }
    if (revert_needed) continue;
    // g
    if (input == "bye" || input == "Bye" || input == "quit" || input == "Quit") {
      cout << "Ok Bye. Nice being a force of change in your life." << endl;
      quit = true;
    }
    if (quit) break;
    // h
    if (rand() % 10 == 8 || rand() % 10 == 9) {
      cout << "Huh? Why do you say: " << input << "?" << endl;
    } else {
      cout << rotate_vowels(input) << "?" << endl;
    }
  }
}
