#include "Sequence.h"
#include <assert.h>
#include <iostream>

namespace cs_sequence {

    Sequence::Sequence() {
        tailPtr = headPtr = cursor = precursor = nullptr;
        numItems = 0;
    }
        
    Sequence::~Sequence() {
        clear();
    }

    Sequence::Sequence(const Sequence &s) {
        copy(s);
    }

    Sequence Sequence::operator=(const Sequence& s) {
        if (this != &s) {
            clear();
            copy(s);
        }

    
        return *this;
    
    }

    void Sequence::start() {
        if (numItems != 0) {
            cursor = headPtr;
            precursor = nullptr;
        }
    }
        
    void Sequence::advance() {
        assert(is_item());

        if (cursor == tailPtr) {
            cursor = nullptr;
            precursor = nullptr;
        } 
        else {
            precursor = cursor;
            cursor = cursor->next; 
        }
    }
        
    void Sequence::insert(const value_type& entry) {
        node* new_node = new node;
        new_node->data = entry;
        numItems++;
        
        if (cursor == headPtr || cursor == nullptr) {
            new_node->next = headPtr;  
            headPtr = new_node;
            if (numItems == 1) tailPtr = new_node;

        } else {                                     
            new_node->next = cursor;                   
            precursor->next = new_node;
        }
        
        cursor = new_node;
    } 

    void Sequence::copy(const Sequence &s) {
        if (s.headPtr == nullptr) {
            headPtr = tailPtr = cursor = precursor = nullptr;
            numItems = 0;
        } else {
            headPtr = new node;
            headPtr->data = s.headPtr->data;

            node* newListPtr = headPtr;
            node* sourcePtr = s.headPtr->next;

            while (sourcePtr != nullptr) {
                newListPtr->next = new node;
                newListPtr = newListPtr->next;
                newListPtr->data = sourcePtr->data;
                sourcePtr = sourcePtr->next;
            }


            numItems = s.numItems;
            cursor = s.cursor;
            precursor = s.precursor;
            tailPtr = s.tailPtr;
            headPtr = s.headPtr;

            newListPtr->next = nullptr;
        }


    }

    void Sequence::clear() {

        node* tempptr = headPtr;
        while (tempptr != nullptr) {
            headPtr = headPtr -> next;
            delete tempptr;
            tempptr = headPtr;
        }

        tailPtr = cursor = precursor = headPtr = nullptr;
        numItems = 0;
    }

    void Sequence::attach(const value_type& entry) {

        node* new_node = new node;
        new_node->data = entry;
        new_node->next = nullptr;

        if (numItems == 0) {
            headPtr = new_node;
            tailPtr = new_node;
        }
        else if (cursor == tailPtr || cursor == nullptr) {
            precursor = tailPtr;
            tailPtr->next = new_node;
            tailPtr = new_node;
        }
        else {
            new_node->next = cursor->next;
            cursor->next = new_node;
            precursor = cursor;   
        }

        cursor = new_node;
        numItems++;
    }
    void Sequence::remove_current() {
        assert(is_item());

        // If cursor is at head
        if (cursor == headPtr) {
            headPtr = headPtr->next;
            delete cursor;
            cursor = headPtr;
            if (cursor == nullptr) {
                tailPtr = nullptr;
            }
        } else {
            precursor->next = cursor->next;
            if (cursor == tailPtr) {
                tailPtr = precursor;
            }
            delete cursor;
            cursor = precursor->next;
        }

        numItems--;
    }

        
    Sequence::size_type Sequence::size() const {
        return numItems;
    }
        
    bool Sequence::is_item() const {

        return cursor != nullptr;
    }

    Sequence::value_type Sequence::current() const {
        assert(is_item());

        return cursor->data;
    }
}