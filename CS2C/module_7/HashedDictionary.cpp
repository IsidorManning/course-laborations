#include "HashedDictionary.h"
#include "HashedEntry.h"
#include "HashedEntry.cpp"


template<class KeyType, class ItemType> 
bool HashedDictionary<KeyType, ItemType>::isEmpty() const {
   return itemCount == 0;
}



template<class KeyType, class ItemType> 
int HashedDictionary<KeyType, ItemType>::getNumberOfItems() const {
   return itemCount;
}



template <class KeyType, class ItemType>
bool HashedDictionary<KeyType, ItemType>::add(const KeyType& searchKey, const ItemType& newItem)
{
   // Create entry to add to dictionary
   HashedEntry<KeyType, ItemType>* entryToAddPtr =
                  new HashedEntry<KeyType, ItemType>(newItem, searchKey);
   
   // Compute the hashed index into the array
   int itemHashIndex = getHashIndex(searchKey);

   // Add the entry to the chain at itemHashIndex
   if (hashTable[itemHashIndex] == nullptr) {
      hashTable[itemHashIndex] = entryToAddPtr;
   } else {
      entryToAddPtr->setNext(hashTable[itemHashIndex]);
      hashTable[itemHashIndex] = entryToAddPtr;
   }
   
   itemCount++;
   return true;
}



template <class KeyType, class ItemType>
bool HashedDictionary<KeyType, ItemType>::remove(const KeyType& searchKey)
{
   bool itemFound = false;
   
   // Compute the hashed index into the array
   int itemHashIndex = getHashIndex(searchKey);
   if (hashTable[itemHashIndex] != nullptr)
   {
      // Special case - first node has target
      if (searchKey == hashTable[itemHashIndex]->getKey())
      {
         HashedEntry<KeyType, ItemType>* entryToRemovePtr =
         hashTable[itemHashIndex];
         hashTable[itemHashIndex] = hashTable[itemHashIndex]->getNext();
         delete entryToRemovePtr;

         itemCount--;
         itemFound = true;
      }
      else // Search the rest of the chain
      {
         HashedEntry<KeyType, ItemType>* prevPtr = hashTable[itemHashIndex];
         HashedEntry<KeyType, ItemType>* curPtr = prevPtr->getNext();
         while ((curPtr != nullptr) && !itemFound )
         {
            // Found item in chain so remove that node
            if (searchKey == curPtr->getKey())
            {
               prevPtr->setNext(curPtr->getNext());
               delete curPtr;

               itemCount--;
               itemFound = true;
            }
            else // Look at next entry in chain
            {
               prevPtr = curPtr;
               curPtr = curPtr->getNext();
            } 
         } 
      } 
   } 
   
   return itemFound;
} 



template<class KeyType, class ItemType> 
void HashedDictionary<KeyType, ItemType>::clear() {
   for (int i = 0; i < hashTableSize; ++i) {
      if (hashTable[i] != nullptr) {
         delete hashTable[i];
         hashTable[i] = nullptr;
      }
   }
   itemCount = 0;
}



template<class KeyType, class ItemType> 
ItemType HashedDictionary<KeyType, ItemType>::getItem(const KeyType &searchKey) const {
   int hashIndex = getHashIndex(searchKey);
   HashedEntry<KeyType, ItemType>* currentEntry = hashTable[hashIndex];

   while (currentEntry != nullptr) {
      if (currentEntry->getKey() == searchKey) {
         return currentEntry->getItem();
      }
      currentEntry = currentEntry->getNext();
   }
   return ItemType();
}



template<class KeyType, class ItemType> 
bool HashedDictionary<KeyType, ItemType>::contains(const KeyType &searchKey) const {
   int hashIndex = getHashIndex(searchKey); // Get the hash index for the search key
   
   HashedEntry<KeyType, ItemType>* currentEntry = hashTable[hashIndex];
   while (currentEntry != nullptr) {
      if (currentEntry->getKey() == searchKey) {
         return true; 
      }
      currentEntry = currentEntry->getNext(); 
   }
   
   return false; 
}




template<class KeyType, class ItemType> 
HashedDictionary<KeyType, ItemType>::HashedDictionary() {
   hashTableSize = DEFAULT_SIZE;
   hashTable = new HashedEntry<KeyType, ItemType>*[DEFAULT_SIZE]; 
   itemCount = 0;
}



template<class KeyType, class ItemType> 
HashedDictionary<KeyType, ItemType>::HashedDictionary(const HashedDictionary<KeyType, ItemType> &other) {
   hashTableSize = other.hashTableSize;
   hashTable = new HashedEntry<KeyType, ItemType>*[hashTableSize]; 
   itemCount = other.itemCount;

   for (int i = 0; i < hashTableSize; ++i) {
      if (other.hashTable[i] != nullptr) {
         // Invoke compiler generated copy constructor for HashedEntry
         hashTable[i] = new HashedEntry<KeyType, ItemType>(*other.hashTable[i]);
      } else {
         hashTable[i] = nullptr;
      }
   }
}



template<class KeyType, class ItemType> 
HashedDictionary<KeyType, ItemType>::~HashedDictionary() {
   clear();
   delete[] hashTable;
}



template <class KeyType, class ItemType>
int HashedDictionary<KeyType, ItemType>::getHashIndex(const KeyType& searchKey) const {
   int asciiSum = 0;
   for (char character : searchKey) {
      asciiSum += int(character);
   }
   return asciiSum % hashTableSize;
}



template<class KeyType, class ItemType> 
void HashedDictionary<KeyType, ItemType>::display() {
   std::cout << "Current size: " << itemCount << std::endl;

   for (int i = 0; i < hashTableSize; ++i) {
      HashedEntry<KeyType, ItemType>* currentEntry = hashTable[i];
      
      std::cout << "Item lastname: " << currentEntry->getItem().lastname << " ";
      std::cout << "Item firstname: " << currentEntry->getItem().firstname << std::endl;
      
   }
}



template<class KeyType, class ItemType>
HashedDictionary<KeyType, ItemType>& HashedDictionary<KeyType, ItemType>::operator=(const HashedDictionary<KeyType, ItemType>& other) {
   if (this != &other) {
      clear();

      hashTableSize = other.hashTableSize;
      itemCount = other.itemCount;
      hashTable = new HashedEntry<KeyType, ItemType>*[hashTableSize];

      for (int i = 0; i < hashTableSize; ++i) {
         if (other.hashTable[i] != nullptr) {
            // Invoke compiler generated copy constructor for HashedEntry
            hashTable[i] = new HashedEntry<KeyType, ItemType>(*other.hashTable[i]);
         } else {
            hashTable[i] = nullptr;
         }
      }
   }
   return *this;
}
