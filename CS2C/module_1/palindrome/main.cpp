/** main.cpp
 * 
 * @name Isior Manning
 * @class CS2C with Prof. David Harden
 * @date 04/09/2024
 * 
*/

#include <iostream>
#include <deque>

using namespace std;

/**
 * @brief Check if a deque of characters is a palindrome.
 * 
 * This function checks if a deque of characters forms a palindrome.
 * 
 * @param lineDeque The deque of characters to be checked for palindrome.
 * @return true if the deque forms a palindrome, false otherwise.
 */
bool isPalindrome(deque<char> lineDeque) {
    while (lineDeque.size() > 1) {
        if (lineDeque.front() != lineDeque.back()) {
            return false;
        }
        lineDeque.pop_back();
        lineDeque.pop_front();
    }

    return true;
}

/**
 * @brief Main function to check if a string is a palindrome for a user 
 * inputted word.
 * 
 * This function checks if a given string is a palindrome (t reads the same 
 * forwards and backwards). It ignores non-alphabetic characters from the input 
 * string and then checks if the resulting string is a palindrome.
 * 
 * @return 0 indicating successful execution of the program.
 */
int main() {
    string line;
    bool result;

    getline(cin, line);

    // Create a deque to store alphabetic characters from the input line
    deque<char> lineDeque;

    for (char character : line) {
        if (isalpha(character)) {
            lineDeque.push_back(character);
        }
    }

    result = isPalindrome(lineDeque);

    if (result) {
        cout << "Yes, \"" << line << "\" is a palindrome." << endl;
    } else {
        cout << "No, \"" << line << "\" is not a palindrome." << endl;
    }

    return 0; 
}
