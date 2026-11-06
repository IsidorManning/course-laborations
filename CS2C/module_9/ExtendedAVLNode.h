#ifndef EXTENDEDAVLNODE_H
#define EXTENDEDAVLNODE_H

#include "AVLNode.h"

class ExtendedAVLNode : public AVLNode {
private:
   int subtreeKeyCount;

public:
   ExtendedAVLNode(int nodeKey) : AVLNode(nodeKey), subtreeKeyCount(1) {
   }

   virtual int GetSubtreeKeyCount() override {
      return subtreeKeyCount;
   }

   void UpdateSubtreeKeyCount() {
      ExtendedAVLNode* leftChild = (ExtendedAVLNode*)GetLeft();
      ExtendedAVLNode* rightChild = (ExtendedAVLNode*)GetRight();
      
      int leftCount = 0;
      int rightCount = 0;

      if (leftChild != nullptr) leftCount = leftChild->GetSubtreeKeyCount();
      if (rightChild != nullptr) rightCount = rightChild->GetSubtreeKeyCount();

      subtreeKeyCount = leftCount + rightCount + 1;
   }

   virtual void SetLeft(BSTNode* newLeftChild) override {
      AVLNode::SetLeft(newLeftChild);
      UpdateSubtreeKeyCount();
   }

   virtual void SetRight(BSTNode* newRightChild) override {
      AVLNode::SetRight(newRightChild);
      UpdateSubtreeKeyCount();
   }
};

#endif
