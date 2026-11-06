// Student ID: 20556164

// Created by Anand Venkataraman on 8/9/19.
// Copyright © 2019 Anand Venkataraman. All rights reserved.

#include <iostream>
#include <sstream>

using namespace std;

// Give the user 6 chances to guess the secret number n (0-10). If they get it,
// say so and return true. Else say so and return false.
bool play_game(int n) {
  cout << "Welcome to my number guessing game" << endl << endl;
  for (int i = 1; i <= 6; ++i) {
    int guess;
    string user_input;
    cout << "Enter your guess: ";
    getline(cin, user_input);
    istringstream(user_input) >> guess;
    cout << endl << "You entered: " << user_input << endl;
    if (guess == n) {
      cout << "You found it in " << i << " guess(es)." << endl;
      return true;
    }
  }
  cout << endl << "I'm sorry. You didn't find my number." << endl << "It was " << n;
  return false;
}

// Calculate e^x using the series summation up to exactly the first
// n terms including the 0th term.
double etox(double x, size_t n) {
  if (x == 0) return 1; // e^0 is 1
  if (n == 0) return 0;
  double result = 1; // Initialize the result to 1
  double term = 1; // Initialize the first term
  for (size_t k = 1; k < n; ++k) {
      term *= x / k;
      result += term;
  }
  return result;
}

// Return the number of occurrences of char c in string s
size_t count_chars(string s, char c) {
  size_t count = 0;
  for (char character : s) {
    if (character == c) {
      ++count;
    }
  }
  return count;
}

// Use Euclid's algorithm to calculate the GCD of the given numbers
size_t gcd(size_t a, size_t b) {
  if (a == 0) return b;
  if (b == 0) return a;
  int larger = a; int smaller = b; // initilization
  if (b >= a) {
    larger = b;
    smaller = a;
  }
  size_t r = larger; size_t previous_r; // initilization
  while (r != 0) {
    previous_r = r;
    r = larger % smaller;
    larger = smaller;
    smaller = r;

  }
  return previous_r;
}

// Return a string of the form n1,n2,n3,... for the given AP.
string get_ap_terms(int a, int d, size_t n) {
  if (n == 1) return to_string(a);
  stringstream ap_stream;

  for (size_t i = 0; i < n; ++i) {
    int term = a + i * d;  
    if (i+1 == n) {
      ap_stream << term;
    } else {
      ap_stream << term << ",";
    } 
  }
  return ap_stream.str();
}

// Return a string of the form n1,n2,n3,... for the given GP.
string get_gp_terms(double a, double r, size_t n) {
  stringstream gp_stream; 
  if (n == 0) return "";
  if (n == 1) {
    gp_stream << a;;
    return gp_stream.str();
  } 
  gp_stream << a << ","; // Initilization with the first term already added
  double exponentiation = 1;
  for (size_t i = 2; i <= n; ++i) {
    exponentiation *= r;
    double term = a * exponentiation;
    if (term != 0) {
      gp_stream << term;
      if (i < n) {
        gp_stream << ",";
      }
    }  
  }
  return gp_stream.str();
}

double get_nth_fibonacci_number(size_t n) {
  double predecessor_1 = 1; double predecessor_2 = 1; // initilization with the first two terms already added
  double term;
  for (size_t i = 3; i <= n; ++i) {
    term = predecessor_1 + predecessor_2;
    predecessor_2 = predecessor_1;
    predecessor_1 = term;
  }
  return predecessor_1;
}
