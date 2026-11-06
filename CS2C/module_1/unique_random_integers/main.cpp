/** main.cpp
 * 
 * @name Isior Manning
 * @class CS2C with Prof. David Harden
 * @date 04/09/2024
 * 
 * 
*/

#include <iostream>
#include <vector>
#include <set>
using namespace std;



void PrintNums(vector<int> nums, int size);
vector<int> UniqueRandomInts(unsigned int howMany, int maxNum, int& retries);


int main() {
    int howMany;
    int maxNum;
    int retries;

    cin >> howMany;
    cin >> maxNum;
    vector<int> uniqueInts;

    srand(641);                      // Seed random number generator for testing

    uniqueInts = UniqueRandomInts(howMany, maxNum, retries);
    PrintNums(uniqueInts, howMany);
    cout << "  [" << retries << " retries]" << endl;
}





// Print the integers in vector nums separated by a space
void PrintNums(vector<int> nums, int size) {
    for (int i = 0; i < size; ++i) {
        cout << nums.at(i) << " ";
    }
}


/** 
 * @brief Generate unique random integers within a specified range.
 * 
 * @details This function generates a specified number of unique random  
 * integers within the range [0, maxNum).
 * If a generated number has already been generated before, it retries until a 
 * unique number is generated.
 * 
 * @param howMany Number of unique integers to generate.
 * @param maxNum Upper limit (exclusive) for the generated random numbers. 
 * @param retries Total number of retries made during the generation process.
 *                This parameter is passed by reference and is updated with the 
 *                total number of retries made.
 * @return A vector containing unique random integers within the specified range.
*/ 
vector<int> UniqueRandomInts(unsigned int howMany, int maxNum, int& retries) {
    int nextRand;
    retries = 0; 
    set<int> alreadySeen;
    vector<int> nums; 

    while (howMany != nums.size()) {
        nextRand = rand() % maxNum; 

        // If the generated number is already seen, increment the retry count
        if (alreadySeen.count(nextRand)) {
            retries++;
        } else {
            // If the generated number is unique, add it to the set of already seen numbers
            // and to the vector of generated numbers
            alreadySeen.insert(nextRand);
            nums.push_back(nextRand);
        }
    }

    return nums;
}


