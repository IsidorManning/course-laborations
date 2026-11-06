/** main.cpp
 * 
 * @name Isior Manning
 * @class CS2C with Prof. David Harden
 * @date 04/09/2024
 * 
*/

#include <queue>
#include <iostream>

using namespace std;

/**
 * @brief Main function for simulating a ticketing service.
 * 
 * This function implements the ticketing service where users join a queue to purchase 
 * tickets.
 * 
 * @details The core of this function involves creating a queue named 
 * 'peopleInQueue' to store the names of people in the queue, inputted by the user.
 * If the person's name is "You", record their position in the queue since we want to use it 
 * later on. Finally, we simulate the process of people purchasing tickets until the position
 * where "You" is, is first in the queue.
 * 
 * @return 0 indicating successful execution of the program.
 */
int main () {
    string personName = ""; 
    int counter = 0; 
    int youPosition; 

    queue<string> peopleInQueue; 

    getline(cin, personName);
    while (personName != "-1") {
        peopleInQueue.push(personName); 
        ++counter; 
        if (personName == "You") {
            youPosition = counter;
        } 

        getline(cin, personName);
    }

    cout << "Welcome to the ticketing service... " << endl;
    cout << "You are number " << youPosition << " in the queue." << endl;

    // Simulate the process of people purchasing tickets until the user's position
    while (youPosition > 1) {
        string name = peopleInQueue.front(); 
        cout << name << " has purchased a ticket." << endl; 
        peopleInQueue.pop();
        youPosition--; 

        cout << "You are now number " << youPosition << endl; 
    }
   
    cout << "You can now purchase your ticket!" << endl;

    return 0; 
}
