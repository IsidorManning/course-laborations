/** main.cpp
 * 
 * @name Isior Manning
 * @class CS2C with Prof. David Harden
 * @date 04/09/2024
 * 
*/

#include <iostream>
#include "ArrayQueue.h"
#include "PrecondViolatedExcep.h"


/**
 * @brief Default constructor for ArrayQueue class.
 * 
 * @post The queue is initialized to be empty with 
 * capacity equal to DEFAULT_CAPACITY.
 */
template<class ItemType>
ArrayQueue<ItemType>::ArrayQueue() {
    capacity = DEFAULT_CAPACITY;
    items = new ItemType[capacity];

    qfront = 0;
    back = capacity - 1;
    numItems = 0;
}



/**
 * @brief Copy constructor for ArrayQueue class.
 * 
 * @details Constructs a new queue as a copy of another queue.
 * 
 * @param other The queue to be copied.
 * 
 * @post The current queue is initialized as an identical 
 * copy of the other queue.
 */
template<class ItemType>
ArrayQueue<ItemType>::ArrayQueue(const ArrayQueue& other) {
    numItems = other.numItems;
    capacity = other.capacity;
    qfront = other.qfront;
    back = other.back;
    
    items = new ItemType[capacity];

    // Copy elements from the other array to the new array
    for (int i = 0; i < numItems; ++i) {
        items[i] = other.items[i];
    }
}



template<class ItemType>
ArrayQueue<ItemType>::~ArrayQueue() {
    delete[] items;
}



/**
 * @brief Assignment operator for ArrayQueue class.
 * 
 * @details Assigns the contents of another queue to this queeu.
 * 
 * @param other The queue to be assigned.
 * 
 * @return A reference to the current queue after assignment.
 * 
 * @post The current queue is assigned the same contents 
 * as the other queue.
 */
template<class ItemType>
ArrayQueue<ItemType>& ArrayQueue<ItemType>::operator=(const ArrayQueue& other) {
    if (this != &other) {
        delete[] items; // Deallocate existing memory to avoid memory leaks

        capacity = other.capacity;
        numItems = other.numItems;
        qfront = other.qfront;
        back = other.back;
        
        items = new ItemType[capacity];
        
        for (int i = 0; i < numItems; ++i) {
            items[i] = other.items[i];
        }
    }

    return *this;
}



template<class ItemType>
bool ArrayQueue<ItemType>::empty() const {
   return numItems == 0;
}



/**
 * @brief Adds a new entry to the back of this queue.
 * 
 * @post If the operation was successful, newEntry is at the back of the queue.
 * 
 * @param newEntry The object to be added as a new entry.
 */
template<class ItemType>
void ArrayQueue<ItemType>::push(const ItemType& newEntry) {
    if (numItems == capacity) resize(); // double capacity

    back = (back + 1) % capacity;
    items[back] = newEntry;
    numItems++;
}


/**
 * @brief Removes the front of this queue.
 * 
 * @pre The queue is not empty.
 * 
 * @post If the operation was successful, the front of the queue has been removed.
 * 
 * @throws PrecondViolatedExcep if the queue is empty when called.
 */
template<class ItemType>
void ArrayQueue<ItemType>::pop() {

    if (empty()) {
        throw PrecondViolatedExcep("Queue is already empty! (empty() returns true)");
    }

    qfront = (qfront + 1) % capacity;
    numItems--;

    if (numItems < capacity / 2) resize();
}




/**
 * @brief Resizes the queue if needed based on the number of items.

 * @post If the operation was successful, 
 * the queue's capacity is adjusted accordingly.
 */
template<class ItemType>
void ArrayQueue<ItemType>::resize() {
    int oldCapacity = capacity;

    // If the capacity is full, we double the capacity.
    // Otherwise, we know that we should halve the capacity since
    // we now know that the call is coming from pop() method.
    if (capacity == numItems) capacity *= 2;
    else capacity /= 2;

    ItemType* newArray = new ItemType[capacity];

    for (int i = 0; i < numItems; i++) {
        newArray[i] = items[(qfront + i) % oldCapacity];
    }

    qfront = 0;
    back = numItems - 1; // Update back index after resizing

    delete[] items;
    items = newArray;
}



template<class ItemType>
ItemType ArrayQueue<ItemType>::front() const {
    if (empty()) {
        throw PrecondViolatedExcep("peekFront() called with empty queue");
    }

   return items[qfront];
}



template<class ItemType>
void ArrayQueue<ItemType>::print() const {
    std::cout << "Here is the queue: ";
    if (empty()) {
        std::cout << "empty";
    } else {
        for (int i = qfront; i != back; i = (i + 1) % capacity) {
            std::cout << items[i] << " ";
        }
        std::cout << items[back];
    }
}
