#include "DictionaryInterface.h"
#include "HashedEntry.h"
#include <iostream>

#ifndef _HASHED_DICTIONARY
#define _HASHED_DICTIONARY

template <class KeyType, class ItemType>
class HashedDictionary : public DictionaryInterface<KeyType, ItemType> {
    private:
        // A pointer to a pointer of type HashedEntry<KeyType, ItemType>. 
        // This means that hashTable will point to a dynamically 
        // allocated array of pointers to HashedEntry objects.
        HashedEntry<KeyType, ItemType>** hashTable; 

        int itemCount; // Count of dictionary entries
        int hashTableSize; // Table size must be prime
        static const int DEFAULT_SIZE = 101;

    public:
        bool isEmpty() const;
        int getNumberOfItems() const;
        bool add(const KeyType& searchKey, const ItemType& newItem);
        bool remove(const KeyType& searchKey);
        void clear();
        ItemType getItem(const KeyType& searchKey) const;
        bool contains(const KeyType& searchKey) const;
        
        HashedDictionary();
        HashedDictionary(const HashedDictionary& other);
        ~HashedDictionary();
        int getHashIndex(const KeyType& searchKey) const;
        void display();
        HashedDictionary &operator=(const HashedDictionary& other); 
};
#endif
