// Student ID: 20556164

#include <string>
#include <vector>
#include "Trie.h"
#include <queue>
#include <sstream>

void Trie::Node::insert(std::string s) {
  Trie::Node *current = this;

  for (const char *str = s.c_str(); *str; str++) {
    char c = *str;

    if ((size_t) c >= current->next.size()) current->next.resize(c + 1);
    
    if (current->next[c] != nullptr) current = current->next[c];
    else current = current->next[c] = new Trie::Node();
  }

  if (current->next.size() < 1) current->next.resize(1);

  if (current->next[0] == nullptr) current->next[0] = new Trie::Node;
}

const Trie::Node* Trie::Node::traverse(std::string s) const {
  const Trie::Node* current = this;

  for (const char* str = s.c_str(); *str; str++) {
    char c = *str;

    if ((size_t)c >= current->next.size()) return nullptr;

    if (current->next[c] != nullptr) current = current->next[c];
    else return nullptr;
  }
  
  return current;
}

bool Trie::Node::lookup(std::string s) const {
  const Trie::Node* lastNode = traverse(s);

  return (lastNode != nullptr) && (lastNode->next[0] != nullptr);
}

Trie::Node::~Node() {
  for (Trie::Node* _child : next) {
    Trie::Node *child = _child;
    child = nullptr;
    delete child;
  }
}

Trie::~Trie() {
  Trie::Node *root = _root;
  root = nullptr;
  delete root;
}

size_t Trie::Node::get_completions(std::vector<std::string> &completions, size_t limit) const {
  completions.clear();

  // Here we declae a struct, holding information about a node in the Trie. It holds
  // a pointer to the node itself, the string representing the string formed so far to
  // reach the node, and lastly, we define a constructor in this struct for initilizing
  // the two preceding values described. 
  struct Continuation {
    const Trie::Node* node;
    std::string string_at_node;
    Continuation(const Node* p, std::string s) : node(p), string_at_node(s) {}
  };

  // Here we define a variable holding the current node which, in our traversal, 
  // is the root node with an empty string. 
  Continuation root = Continuation(this, "");
  // Define a queue which we will use to push back all of our nodes and strings.
  std::queue<Continuation> unprocessed_nodes;
  unprocessed_nodes.push(root); // push back the root node.

  // This loop will stop if the queue is empty or if we exceed our limit.
  while (!unprocessed_nodes.empty() && completions.size() < limit) {
    // retrive the oldest element of the queue and then pop it from our queue
    // since we will now use it and process it.
    Continuation current = unprocessed_nodes.front();
    unprocessed_nodes.pop();

    // We need this if-statement to check if we have a continuation at the 
    // current node.
    if (current.node->next[0] != nullptr) 
      // If we have a valid continuation, we add the currently formed string, so far,
      // to the completions vector.
      completions.push_back(current.string_at_node);

    // Here we loop over all child nodes of the current node.
    for (size_t i = 1; i < current.node->next.size(); ++i) {
      // This if-statement simply checks if we even have a child node.
      if (current.node->next[i] != nullptr) {
        // If we do have a child node, it means that we have another, new, continuation
        // that we can create. The new string would be the original, so far, formed string,
        // concatinated with the child nodes character, i.
        std::string continued_string = current.string_at_node + static_cast<char>(i);
        // Now we can create a new continuation object with this new child node and
        // and its new string. 
        Continuation new_continuation = Continuation(current.node->next[i], continued_string);
        // Lastly, we push back this new continuation to our unprocessed_nodes vector.
        unprocessed_nodes.push(new_continuation);
      }
    }
  }

  return completions.size();
}

size_t Trie::get_completions(std::string s, std::vector<std::string> &completions, size_t limit) const {
  const Trie::Node* node = _root->traverse(s);

  if (node == nullptr) return 0;

  node->get_completions(completions, limit);

  return completions.size();
}

std::string Trie::to_string(size_t limit) const {
  std::stringstream repr;
  repr << "# Trie contents" << std::endl;

  std::vector<std::string> completions;
  get_completions("", completions, limit);

  for (const std::string& completion : completions) repr << completion << std::endl;
  
  if (completions.size() >= limit) repr << "..." << std::endl;

  return repr.str();
}

size_t Trie::trie_sort(std::vector<std::string>& vec) const {
  vec.clear();

  size_t totalCompletions = get_completions("", vec, SIZE_MAX);

  return totalCompletions;
}