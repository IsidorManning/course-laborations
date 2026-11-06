/** main.cpp
 * 
 * @name Isior Manning
 * @class CS2C with Prof. David Harden
 * @date 04/09/2024
 * 
 * @details 
 * 
*/

#include <map>
#include <string>
#include <iostream>

using namespace std;

/**
 * @brief Main function for updating student grades.
 * 
 * This function allows the user to input a student's name and their new grade.
 * It then updates the grade for the specified student and displays both the original
 * and the updated grades.
 * 
 * @details We initialize a map named 'studentGrades' to store student's names and 
 * grades. Then, read the name of the student and their new grade from the user, 
 * output the original grade of the student, update the grade of the student in the map,
 * and finally, output the new grade of the student.
 * 
 * @return 0 indicating successful execution of the program.
 */
int main () {
    string studentName; 
    double studentGrade; 
    
    // A map storing student names and their corresponding grades.
    map<string, double> studentGrades; 

    // Pre-entered students' grades
    studentGrades.emplace("Harry Rawlins", 84.3);
    studentGrades.emplace("Stephanie Kong", 91.0);
    studentGrades.emplace("Shailen Tennyson", 78.6);
    studentGrades.emplace("Quincy Wraight", 65.4);
    studentGrades.emplace("Janine Antinori", 98.2);

    getline(cin, studentName); 
    cin >> studentGrade; 

    cout << studentName << "'s original grade: " << studentGrades.at(studentName) << endl;
    studentGrades.at(studentName) = studentGrade;
    cout << studentName << "'s new grade: " << studentGrades.at(studentName) << endl;

    return 0; 
}
