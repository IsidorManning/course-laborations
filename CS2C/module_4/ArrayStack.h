/** main.cpp
 * 
 * @name Isior Manning
 * @class CS2C with Prof. David Harden
 * @date 04/09/2024
 * 
*/

#ifndef ARRAY_STACK_H
#define ARRAY_STACK_H

#include "StackInterface.h"

namespace cs_stack {
    /**
     * @file ArrayStack.h
     * @brief Declaration of the ArrayStack class.
     */

    /**
     * @brief Array-based implementation of a stack.
     *
     * The ArrayStack class provides a stack data 
     * structure implemented using an array.
     * It supports operations such as push, pop, top, and 
     * checking if the stack is empty. It also includes
     * methods for resizing the array, and an assigment operator.
     *
     * @tparam ItemType The type of elements stored in the stack.
     */
    template<class ItemType>
    class ArrayStack : public StackInterface<ItemType>
    {
        private:
            static const int DEFAULT_CAPACITY = 1;
            ItemType* items; 
            int numItems;
            int capacity;
    
        public:
            class StackEmptyError {};
            ArrayStack();

            ArrayStack(const ArrayStack& other);
            ArrayStack &operator=(const ArrayStack& other); 
            ~ArrayStack(); 
            void resize();

            bool empty() const;
            void push(const ItemType& newEntry);
            void pop();
            ItemType top() const;
    };
}

#endif