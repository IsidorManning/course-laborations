/** BSTChecker.h
 * 
 * @name Isior Manning
 * @class CS2C with Prof. David Harden
 * @date 04/09/2024
 * 
*/

#ifndef BSTCHECKER_H
#define BSTCHECKER_H

#include "Node.h"
// Include the <limits> header for numeric_limits. We will need these
// limits as the initial upper and lower range of the accepted values
// for a certain subtree in the binary search tree.
#include <limits> 
// Include the <unordered_set> header for unordered_set. We will need
// this data structure in order to keep track of the unique nodes thta
// already have been visited. This approach will allow us to easily
// idetify duplicates and incorrect node pointers.
#include <unordered_set>

using namespace std;



class BSTChecker {
   public:
      /**
       * Check the validity of a binary search tree.
       * 
       * @param rootNode The root node of the binary search tree.
       * @return A pointer to the node that violates the BST property, 
       * or nullptr if the tree is valid.
       */
      static Node* CheckBSTValidity(Node* rootNode) {
         // Set to keep track of visited nodes during traversal
         unordered_set<Node*> visitedNodes;

         int upperLimit = numeric_limits<int>::max();
         int lowerLimit = numeric_limits<int>::min();
        // Call the helper function to perform the recursive BST validity check
         return CheckBSTValidityHelper(rootNode, lowerLimit, upperLimit, visitedNodes);
      }

   private:
      /**
       * Helper function to recursively check the validity of a binary search tree.
       * 
       * @param node The current node being examined.
       * @param minValue The minimum value allowed for keys in the subtree rooted 
       * at the current node.
       * @param maxValue The maximum value allowed for keys in the subtree rooted at 
       * the current node.
       * @param visitedNodes Set of visited nodes during traversal.
       * @return A pointer to the node that violates the BST property, 
       * or nullptr if the subtree is valid.
       */
      static Node* CheckBSTValidityHelper(Node* node, int minValue, int maxValue, 
      unordered_set<Node*>& visitedNodes) {

         // Base case: return nullptr if node itself is nullptr. A node that is 
         // nullptr is always considered valid.
         if (node == nullptr) return nullptr;

        // Check if the children of the current node have been visited previously. If
        // so, the current node is invalid. Otherwise, if the node has not been visited,
        // we add it to the set of visited nodes.
         if (childrenHaveBeenVisited(node, visitedNodes)) return node; 
         visitedNodes.insert(node);

         // Check if the current node violates the BST property
         if (checkBSTProperty(node, minValue, maxValue)) return node;

         // Recursively check the left subtree for any invalid nodes. 
         // If we find a invalid node in the left subtree, we return it.
         Node* leftCheck = CheckBSTValidityHelper(node->left, minValue, node->key, visitedNodes);
         if (leftCheck != nullptr) return leftCheck; 

         // Recursively check the right subtree for any invalid nodes
         // If we find a invalid node in the right subtree, we return it.
         Node* rightCheck = CheckBSTValidityHelper(node->right, node->key, maxValue, visitedNodes);
         if (rightCheck != nullptr) return rightCheck;

         // Return nullptr if no violation is found in the subtree.
         return nullptr;
   }



   /**
    * Check if the children of a node have been visited previously.
    * 
    * @param node The node whose children are to be checked.
    * @param visitedNodes The set of visited nodes during traversal.
    * @return True if either the left or right child of the node has been visited; 
    * false otherwise.
    */
   static bool childrenHaveBeenVisited(Node* node, unordered_set<Node*>& visitedNodes) {
      return visitedNodes.count(node->left) > 0 
         || visitedNodes.count(node->right) > 0;
   }



   /**
    * Check if a node violates the BST property: Any node in a node's left subtree
    * should be smaller than itself, and any node in a node's right subtree should be
    * larger than itself
    * 
    * @param node The node to be checked.
    * @param minValue The minimum value the node's key can have.
    * @param maxValue The maximum value the node's key can have.
    * @return True if the node's key violates the BST property; false otherwise.
    */
   static bool checkBSTProperty(Node* node, int minValue, int maxValue) {
      return node->key < minValue || node->key > maxValue;
   }
};

#endif 
