/** main.cpp
 * 
 * @name Isior Manning
 * @class CS2C with Prof. David Harden
 * @date 04/09/2024
 * 
 * This file contains functions for evaluating an infix 
 * expression. 
*/

#include <cassert>
#include "ArrayStack.h"
#include <iostream>

namespace cs_stack {
    /**
     * @brief Default constructor for ArrayStack class.
     * 
     * @details Constructs an empty stack with default capacity.
     * 
     * @post The stack is initialized to be empty with 
     * capacity equal to DEFAULT_CAPACITY.
     */
    template<class ItemType>
    ArrayStack<ItemType>::ArrayStack() {
        numItems = 0;
        capacity = DEFAULT_CAPACITY;
        items = new ItemType[capacity];
    }



    /**
     * @brief Copy constructor for ArrayStack class.
     * 
     * @details Constructs a new stack as a copy of another stack.
     * 
     * @param other The stack to be copied.
     * 
     * @post The current stack is initialized as an identical 
     * copy of the other stack.
     */
    template<class ItemType>
    ArrayStack<ItemType>::ArrayStack(const ArrayStack& other) {
        numItems = other.numItems;
        capacity = other.capacity;
        
        items = new ItemType[capacity];

        // Copy elements from the other array to the new array
        for (int i = 0; i < numItems; ++i) {
            items[i] = other.items[i];
        }
    }



    /**
     * @brief Assignment operator for ArrayStack class.
     * 
     * @details Assigns the contents of another stack to this stack.
     * 
     * @param other The stack to be assigned.
     * 
     * @return A reference to the current stack after assignment.
     * 
     * @post The current stack is assigned the same contents 
     * as the other stack.
     */
    template<class ItemType>
    ArrayStack<ItemType>& ArrayStack<ItemType>::operator=(const ArrayStack& other) {
        if (this != &other) {
            delete[] items; // Deallocate existing resources

            capacity = other.capacity;
            numItems = other.numItems;
            
            // Allocate new memory for the copied array
            items = new ItemType[capacity];
            
            // Copy elements from the other array to the new array
            for (int i = 0; i < numItems; ++i) {
                items[i] = other.items[i];
            }
        }

        return *this;
    }



    template<class ItemType>
    ArrayStack<ItemType>::~ArrayStack() {
        delete[] items;
    }



    template<class ItemType>
    bool ArrayStack<ItemType>::empty() const {
        return numItems == 0;
    }



    /**
     * @brief Adds a new item to the top of the stack.
     * 
     * @details If the stack is full, the capacity is doubled 
     * before adding the new item.
     * 
     * @tparam ItemType The type of elements stored in the stack.
     * 
     * @param newEntry The new item to be added to the stack.
     * 
     * @post If the stack was full, the capacity is doubled and 
     * the new item is added to the top of the stack.
     */
    template<class ItemType>
    void ArrayStack<ItemType>::push(const ItemType& newEntry) {
        if (numItems == capacity) {
            resize();
        } 
        items[numItems] = newEntry;
        numItems++;
    }


    /**
     * @brief Resizes the array to accommodate more elements.
     * 
     * @details Doubles the capacity of the array and copies 
     * existing elements to the new array.
     * 
     * @tparam ItemType The type of elements stored in the stack.
     * 
     * @post The array's capacity is doubled and existing 
     * elements are preserved in the new array.
     */
    template<class ItemType>
    void ArrayStack<ItemType>::resize() {
        capacity *= 2;

        ItemType* newArray = new ItemType[capacity];

        for (int i = 0; i < numItems; i++) {
            newArray[i] = items[i];
        }

        delete[] items;
        items = newArray;
    }



    template<class ItemType>
    void ArrayStack<ItemType>::pop() {
        if (!empty()){
            numItems--;
        } else {
            throw StackEmptyError();
        }
    }



    template<class ItemType> 
    ItemType ArrayStack<ItemType>::top() const {
        if (!empty()) {
            return items[numItems - 1];
        } else {
            throw StackEmptyError();
        }
    }
}