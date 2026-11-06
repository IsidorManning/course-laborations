#include "sequence.cpp"
#include <iostream>

using namespace std;
using namespace cs_sequence;

int main() {
	int numbers[] = { 15, 39, 77, 14 };
	int numbersSize = sizeof(numbers) / sizeof(numbers[0]);
	
	cout << numbersSize;
	cout << endl;
}