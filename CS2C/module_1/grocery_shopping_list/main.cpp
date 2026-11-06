/** main.cpp
 * 
 * @name Isior Manning
 * @class CS2C with Prof. David Harden
 * @date 04/09/2024
 * 
*/

#include "ListItem.h"
#include <string>
#include <list>
#include <iostream>

using namespace std;

/**
 * @brief The main function that runs the shopping list program
 * 
 * The user input for this program is a series of items for a shopping 
 * list. 
 * 
 * @details The shopping list application starts by creating an empty list
 * called 'shoppingList'. Then, it prompts the user to input items 
 * one by one. For each item entered, the program creates a ListItem object and
 * adds it to the shoppingList. Finally, it prints out each item in the list by 
 * iterating through it and calling the PrintNodeData() method of each ListItem.
 * 
*/
int main () {
    list<ListItem> shoppingList;

    string item;

    getline(cin, item);
    while (item != "-1") {
        ListItem listItem = ListItem(item);
        shoppingList.push_back(listItem);
        
        
        getline(cin, item);
    }

    for (ListItem listItem : shoppingList) {
        listItem.PrintNodeData();
    }

    return 0;
}
