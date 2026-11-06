#ifndef EXTENDEDAVLTREE_H
#define EXTENDEDAVLTREE_H

#include "AVLTree.h"
#include "ExtendedAVLNode.h"
#include <iostream>

class ExtendedAVLTree : public AVLTree {
protected:
   // Each node in an ExtendedAVLTree is an ExtendedAVLNode
   virtual BSTNode* MakeNewNode(int key) override {
      return new ExtendedAVLNode(key);
   }

   virtual void InsertNode(BSTNode* nodeToInsert) override {
      AVLTree::InsertNode(nodeToInsert);
      UpdateSubtreeKeyCountsForAncestors(nodeToInsert);
   }

   virtual bool RemoveExtendedAVLNode(ExtendedAVLNode* nodeToRemove) {
      ExtendedAVLNode* parentHolder = (ExtendedAVLNode*)nodeToRemove->GetParent();
      bool result = AVLTree::RemoveNode(nodeToRemove);
      
      if (result && parentHolder) {
         UpdateSubtreeKeyCountsForAncestors(parentHolder);
      }
      return result;
   }

   virtual bool RemoveNode(BSTNode* nodeToRemove) override {
      return RemoveExtendedAVLNode((ExtendedAVLNode*)nodeToRemove);
   }

private:
   void UpdateSubtreeKeyCountsForAncestors(BSTNode* node) {
      while (node) {
         ExtendedAVLNode* castedNode = (ExtendedAVLNode*)node;
         castedNode->UpdateSubtreeKeyCount();
         node = node->GetParent();
      }
   }

public:
   virtual int GetNthKey(int n) override {
      ExtendedAVLNode* current = (ExtendedAVLNode*)root;

      while (current) {
         ExtendedAVLNode* leftChild = (ExtendedAVLNode*)current->GetLeft();
         ExtendedAVLNode* rightChild = (ExtendedAVLNode*)current->GetRight();

         int leftSubtreeCount;

         if (leftChild) leftSubtreeCount = leftChild->GetSubtreeKeyCount();
         else leftSubtreeCount = 0;
         
         if (n < leftSubtreeCount) {
            current = leftChild;

         } else if (n == leftSubtreeCount || rightChild == nullptr) {
            return current->GetKey();

         } else {
            current = rightChild;
            n = n - (leftSubtreeCount + 1);
         }
      }
      return -1; // If not found
   }
};

#endif
