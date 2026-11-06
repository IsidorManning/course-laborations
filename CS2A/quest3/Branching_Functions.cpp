// Student ID: 20556164

#include <iostream>
using namespace std;

double mean_of_3(int n1, int n2, int n3);
int max_of_5(int n1, int n2, int n3, int n4, int n5);
int min_of_5(int n1, int n2, int n3, int n4, int n5);
bool sides_make_triangle(int a, int b, int c);
bool angles_make_triangle(int A, int B, int C);
bool is_a_leap_year(int year);


// This function returns the mean the three numbers passed
// in as parameters. Note that the mean may not be a round
// number. So you must use the double datatype for it.
double mean_of_3(int n1, int n2, int n3) {
  double answer = (n1 + n2 + n3) / 3.0;
  return answer;
}

// This function returns the maximum of the 5 given numbers
int max_of_5(int n1, int n2, int n3, int n4, int n5) {
  int maximum = n1; // initilization
  if (n2 >= maximum) maximum = n2;
  if (n3 >= maximum) maximum = n3;
  if (n4 >= maximum) maximum = n4;
  if (n5 >= maximum) maximum = n5;
  return maximum;
} 

// This function returns the minimum of the 5 given numbers
int min_of_5(int n1, int n2, int n3, int n4, int n5) {
  int minimum = n1; // initilization
  if (n2 <= minimum) minimum = n2;
  if (n3 <= minimum) minimum = n3;
  if (n4 <= minimum) minimum = n4;
  if (n5 <= minimum) minimum = n5;
  return minimum;
}

// Given three lengths, this function should return whether they can be the
// sides of some triangle. The heuristic you code should check if the
// sum of the two smallest sides is greater than or equal to the third side.
// Treat extreme cases as valid triangles. E.g. a+b == c means valid triangle.
// The challenge is to do it without using arrays
bool sides_make_triangle(int a, int b, int c) {
  int sum_of_two_smallest_sides = 0; // initlization
  if (a >= b && a >= c) {
      sum_of_two_smallest_sides = b + c;
      return sum_of_two_smallest_sides > a;
  } else if (b >= a && b >= c) {
      sum_of_two_smallest_sides = a + c;
      return sum_of_two_smallest_sides > b;
  } else {
      sum_of_two_smallest_sides = a + b;
      return sum_of_two_smallest_sides >= c;
  }
}

// Given three angles as integer degrees, this function should return whether
// they can be internal angles of some triangle. Treat extreme cases as
// valid triangles. E.g. (0, 0, 180) is a valid triangle
bool angles_make_triangle(int A, int B, int C) {
  return A + B + C == 180;
}

// Return true if the year yyyy is a leap year and false if not.
bool is_a_leap_year(int yyyy) {
  if (yyyy % 4 == 0 && yyyy % 100 != 0 ) return true;
  if (yyyy % 100 == 0 && yyyy % 400 == 0) return true;
  return false;
}

/*
int main() {
  double miniquest1 = mean_of_3(-14082,-16253,-22689);
  cout << miniquest1 << endl;

  int miniquest2 = max_of_5(1, 22, 33, 33, 4);
  cout << miniquest2 << endl;

  int miniquest3 = min_of_5(2, 2, 2, 7, 4);
  cout << miniquest3 << endl;

  bool miniquest4 = sides_make_triangle(50, 50, 100);
  cout << miniquest4 << endl;

  bool miniquest5 = angles_make_triangle(180, 0, 0);
  cout << miniquest5 << endl;

  bool miniquest6 = is_a_leap_year(2368);
  cout << miniquest6 << endl;

  return 0;
}
*/