// Student ID: 20556164

#include <string>
#include <sstream>
#include <vector>

#ifndef Tree_h
#define Tree_h


class Tree {
private:
  struct Node {
    std::string _data;
    Node *_sibling, *_child;

    static bool is_equal(const Node *p1, const Node *p2);

    Node(std::string s = "") : _data(s), _sibling(nullptr), _child(nullptr) {}

    Node(const Node &that) { this->operator=(that); }

    const Node &operator=(const Node& that);

    ~Node();

    std::string get_data() const { return _data; }
    void set_data(std::string s) { _data = s; }

    Node *insert_sibling(Node *p);
    
    Node *insert_child(Node *p);

    std::string to_string() const;

    bool operator==(const Node &that) const;

    bool operator!=(const Node &that) const;
  };

  Node *_root;

public:
  Tree();
  ~Tree();

  Tree(const Tree& that) { *this = that; }

  Tree &operator=(const Tree &that);

  std::string to_string() const;

  void make_special_config_1(const std::vector<std::string>& names);

  bool operator==(const Tree &that) const;

  bool operator!=(const Tree &that) const;

  friend std::ostream& operator<<(std::ostream &os, const Tree &tree);

  friend class Tests; // Don't remove this line
};
#endif
