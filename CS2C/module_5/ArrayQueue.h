#ifndef ARRAY_QUEUE_H
#define ARRAY_QUEUE_H

#include "QueueInterface.h"
#include "PrecondViolatedExcep.h"

template<class ItemType>
class ArrayQueue : public QueueInterface<ItemType>
{
    public:
        ArrayQueue();
        ArrayQueue(const ArrayQueue& other);
        ~ArrayQueue(); 

        bool empty() const;
        ItemType front() const;

        void push(const ItemType& newEntry);
        void pop();

        ArrayQueue &operator=(const ArrayQueue& other); 
        void resize();

        void print() const;

    private:
        static const int DEFAULT_CAPACITY = 1;
        ItemType* items; // define a pointer to the items since
        // we are implementing the queue as a dynamic array
        int capacity;
        int qfront;
        int back;
        int numItems;
};

#endif