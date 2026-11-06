// Student ID: 20556164

#include <string>
#include <sstream>
#include <vector>
#include "Tree.h"


bool Tree::Node::is_equal(const Tree::Node *p1, const Tree::Node *p2) {
  if (p1 == nullptr && p2 == nullptr) return true;
  if (p1 != nullptr && p2 != nullptr) {
    if (is_equal(p1->_child, p2->_child) && is_equal(p1->_sibling, p2->_sibling)) {
      return true;
    }
  }
  return false;
}

const Tree::Node &Tree::Node::operator=(const Node& that) {
  if (this != &that) {
    _data = that._data;

    if (that._sibling != nullptr) _sibling = new Node(*that._sibling);
    else _sibling = nullptr;
    
    if (that._child != nullptr) _child = new Node(*that._child);
    else _child = nullptr;
  }
  return *this;
}

Tree::Node::~Node() {
  Node *child = _child; Node *sibling = _sibling;
  child = nullptr; sibling = nullptr;
  delete child; delete sibling;
}

Tree::Node *Tree::Node::insert_sibling(Tree::Node *p) {
  if (_sibling == nullptr) _sibling = p;
  else {
    Node *_current = _sibling;
    while (_current->_sibling != nullptr) _current = _current->_sibling;
    _current->_sibling = p;
  }

  return p;
}

Tree::Node *Tree::Node::insert_child(Tree::Node *p) {
  if (_child == nullptr) _child = p; 
  else _child->insert_sibling(p);
  
  return p;
}

std::string Tree::Node::to_string() const {
  std::stringstream repr;
  repr << _data << " :";

  Node *current = _child;
  while (current != nullptr) {
    repr << " " << current->get_data();
    current = current->_sibling;  // Traverse siblings, not child nodes
  }

  repr << std::endl;

  if (_child != nullptr) {
    repr << "# Child of " << _data << std::endl;
    repr << _child->to_string();
  } 

  if (_sibling != nullptr) {
    repr << "# Next sib of " << _data << std::endl;
    repr << _sibling->to_string();
  }
  
  return repr.str();
}

bool Tree::Node::operator==(const Tree::Node &that) const {
  return is_equal(this, &that);
}

bool Tree::Node::operator!=(const Tree::Node &that) const {
  return !is_equal(this, &that);
}
  
Tree::Tree() {
  _root = new Node; 
  _root->set_data("ROOT");
  _root->_sibling = nullptr;
  _root->_child = nullptr;
}

Tree::~Tree() {
  Tree::Node *root = _root;
  root = nullptr;
  delete root;
}

Tree &Tree::operator=(const Tree &that) {
  if (this != &that) {
    // Delete the existing tree
    delete _root;
    _root = nullptr;

    // Deep copy the tree from the RHS
    if (that._root != nullptr) {
      _root = new Node(*that._root);
    }
  }
  return *this;
}

std::string Tree::to_string() const {
  std::stringstream repr;

  repr << "# Tree rooted at " << _root->get_data() << std::endl;
  repr << "# The following lines are of the form:" << std::endl;
  repr << "#   node: child1 child2..." << std::endl;
  repr << _root->to_string() << "# End of Tree" << std::endl;

  return repr.str();
}

void Tree::make_special_config_1(const std::vector<std::string>& names) {
  Node* root = _root;

  Node* AABA = root->insert_sibling(new Node(names[0]));
  Node* COCO = AABA->insert_child(new Node(names[4]));
  COCO->insert_child(new Node(names[12])); // DIDI
  Node* COBO = AABA->insert_child(new Node(names[5]));
  COBO->insert_child(new Node(names[13])); // DIBI

  Node* ABAB = AABA->insert_sibling(new Node(names[1]));
  Node* COFO = ABAB->insert_child(new Node(names[6]));
  COFO->insert_child(new Node(names[14])); // DIGI
  Node* CODO = ABAB->insert_child(new Node(names[7]));
  CODO->insert_child(new Node(names[15])); // DIFI

  Node* ABBA = ABAB->insert_sibling(new Node(names[2]));
  Node* COHO = ABBA->insert_child(new Node(names[8]));
  COHO->insert_child(new Node(names[16])); // DIJI
  Node* COGO = ABBA->insert_child(new Node(names[9]));
  COGO->insert_child(new Node(names[17])); // DIHI

  Node* BABA = ABBA->insert_sibling(new Node(names[3]));
  Node* COKO = BABA->insert_child(new Node(names[10]));
  COKO->insert_child(new Node(names[18])); // DILI
  Node* COJO = BABA->insert_child(new Node(names[11]));
  COJO->insert_child(new Node(names[19])); // DIKI
} 

bool Tree::operator==(const Tree &that) const {
  if (_root == that._root) return true;
  if (_root != nullptr && that._root != nullptr && *_root == *(that._root)) return true;
  return false;
}

bool Tree::operator!=(const Tree &that) const {
  return !(*this == that);
}

std::ostream& operator<<(std::ostream &os, const Tree &tree) {
  return os;
}
