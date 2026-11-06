#include <iostream>
#include <utility>
#include <vector>
#include <algorithm>
using namespace std;


int main() {
    vector<int> idsVec;
    idsVec.push_back(49);
    idsVec.push_back(87);
    idsVec.push_back(15);
    idsVec.push_back(20);
    idsVec.push_back(31);
    idsVec.push_back(186);
    sort(idsVec.begin(), idsVec.end());

    for (int item : idsVec) {
        cout << item << endl;
    }

   return 0;
}