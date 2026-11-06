// Student ID: 20556164

#ifndef String_List_h
#define String_List_h

#include <iostream>
#include <sstream>

// The semantics of _prev_to_current is such that it always points to the
// node *BEFORE* the current one. This makes the manipulations easy because
// we can only look forward (and not back) in singly linked lists.

// I've included some method header comments below where there's likely to
// be confusion.

class String_List {
  private:
    struct Node {
      std::string data;
      Node *next;
      Node(std::string s = "") : data(s), next(nullptr) {}
    };
    Node *_head, *_tail, *_prev_to_current;
    size_t _size;

  public:
    String_List() {
      _head = new Node("_SENTINEL_");
      _tail = _head; 
      _prev_to_current = _head;
      _size = 0;
    }

    ~String_List() {
      clear();
      _head = nullptr;
    }

    String_List *insert_at_current(std::string s) {
      Node* new_node = new Node(s);
      new_node->next = _prev_to_current->next;
      _prev_to_current->next = new_node;
      if (_prev_to_current == _tail) _tail = new_node;
      ++_size;
      return this;
    }

    String_List *push_front(std::string s) {
      Node *_prev_to_current_holder = _prev_to_current;
      _prev_to_current = _head;
      insert_at_current(s);
      _prev_to_current = _prev_to_current_holder;    
      return this;
    }

    String_List *push_back(std::string s) {
      Node *_prev_to_current_holder = _prev_to_current;     
      _prev_to_current = _tail;
      insert_at_current(s);
      _prev_to_current = _prev_to_current_holder;  
      return this;
    }

    String_List *advance_current() {
      if (_prev_to_current == _tail) return nullptr;
      _prev_to_current = _prev_to_current->next;
      return this;
    }
    
    std::string get_current() const {
      std::string sentinel = "_SENTINEL_";
      if (_prev_to_current->next == nullptr) return sentinel;
      return _prev_to_current->next->data;
    }

    String_List *remove_at_current() {
      _prev_to_current->next = _prev_to_current->next->next;
      --_size;
      return this;
    }

    size_t get_size() const {
      return _size;
    }

    String_List *rewind() {
      _prev_to_current = _head;
      return this;
    }

    void clear() {
      _prev_to_current = _head;
      while (_prev_to_current->next != nullptr) {
        remove_at_current();
      }
      _prev_to_current = _head; _tail = _head;
      _head->next = nullptr;
    }

    std::string& find_item(std::string s) const {
      static std::string sentinel = "_SENTINEL_";
      Node* current = _head->next;
      while (current != nullptr) {
        if (current->data == s) return current->data;
        current = current->next;
      }
      return sentinel;
    }

    std::string to_string() const {
      std::string repr = "# String_List - " + std::to_string(_size) + " entries total. Starting at cursor:\n";
      Node* current = _prev_to_current->next;
      for (int i = 0; i <= 25; i++) {
        if (current != nullptr) {
          if (i == 25 && _size > 25) {
            repr += "...";
            break;
          }
          repr += current->data + "\n";
          current = current->next;
        }
      } 
      return repr;
    }

    friend class Tests; // Don't remove this line
};

#endif 
