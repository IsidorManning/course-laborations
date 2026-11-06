#include <iostream>
#include <fstream>
#include <cassert>
#include "HashedDictionary.h"

using namespace std;

struct FamousPerson {
    string id;
    char taxStatus;
    string lastname;
    string firstname;
    int age;
    string street;
    string zip;
};

void readOnePerson(istream& infile, FamousPerson& readMe);


// the insertion operator overload is just here so that the HashedDictionary
// display function can use it to print FamousPerson objects.
ostream& operator<<(ostream& out, const FamousPerson& printMe);


int main() {
    HashedDictionary<string, FamousPerson> h;
    FamousPerson tempPerson;
    ifstream infile("famous.txt");
    assert(infile);
    
    readOnePerson(infile, tempPerson);

    while (infile) {

        h.add(tempPerson.lastname, tempPerson);

        if (h.contains(tempPerson.lastname)) {;
            cout << "Id: " << tempPerson.id << ". ";
            cout << "First name: " << tempPerson.firstname << ". ";
            cout << "Last name: " << tempPerson.lastname << ". ";
            cout << "Age: " << tempPerson.age << ". ";
            cout << "Street: " << tempPerson.street << ". ";
            cout << "Tax status: " << tempPerson.taxStatus << ". ";
            cout << "zip code: " << tempPerson.zip << ". \r";
        }

        readOnePerson(infile, tempPerson);
    }
    
    // Test copy constructor
    HashedDictionary<string, FamousPerson> h2(h);
    
    h.display();
    h2.display();
    cout << "Number of items currently: " << h.getNumberOfItems() << ". ";
    cout << "Clearing... ";
    h.clear();
    cout << "Number of items: " << h.getNumberOfItems();
}



ostream& operator<<(ostream& out, const FamousPerson& printMe) {
    out << printMe.id << " ";
    out << printMe.taxStatus << " ";
    out << printMe.lastname << " ";
    out << printMe.firstname << " ";
    out << printMe.age << " ";
    out << printMe.street << " ";
    out << printMe.zip;
    return out;
}



void readOnePerson(istream& infile, FamousPerson& readMe) {
    infile >> readMe.id;
    infile >> readMe.taxStatus;
    infile >> readMe.lastname;
    infile >> readMe.firstname;
    infile >> readMe.age;
    infile >> readMe.street;
    infile >> readMe.zip;
}
