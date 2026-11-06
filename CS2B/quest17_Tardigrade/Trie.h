// Student ID: 20556164

#include <vector>
#include <ostream>

#ifndef TRIE_H
#define TRIE_H

class Trie {
private:
  struct Node {
    std::vector<Trie::Node *> next;

    ~Node();

    void insert(std::string s);
    const Node *traverse(std::string s ) const;
    bool lookup(std::string s) const;
    size_t get_completions(std::vector<std::string>& completions, size_t limits) const;
  } *_root;

  const Node *traverse(std::string s) const { return _root->traverse(s); }

public:
  Trie() : _root(new Node()) {}
  ~Trie();

  void insert(std::string s) { _root->insert(s); }
  bool lookup(std::string s) const { return _root->lookup(s); }
  size_t get_completions(std::string s, std::vector<std::string>& completions, size_t limits) const;
  size_t trie_sort(std::vector<std::string>& vec) const;

  std::string to_string(size_t limit) const;
  std::ostream& operator<<(std::ostream& os) { return os << to_string(100); }

  friend class Tests;
};
#endif
