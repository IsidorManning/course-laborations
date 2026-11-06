// Student ID: 20556164

#include <iostream>
#include <sstream>
#include <vector>
#include "Playlist.h"

using namespace std;


Playlist::Song_Entry::Song_Entry(int id, string name) {
  _name = name;
  _id = id;
}

int Playlist::Song_Entry::get_id() const { 
  return _id; 
}

string Playlist::Song_Entry::get_name() const { 
  return _name; 
}

bool Playlist::Song_Entry::set_id(int id) {
  if (id < 0) return false;
  _id = id;
  return true;
}

bool Playlist::Song_Entry::set_name(string name) {
  if (name == "") return false;
  _name = name;
  return true;
}

bool Playlist::Song_Entry::operator==(const Playlist::Song_Entry& that) {
  return this->_id == that._id && this->_name == that._name;
}

bool Playlist::Song_Entry::operator!=(const Playlist::Song_Entry& that) {
  return !(*this == that);
}

ostream &operator<<(ostream &os, const Playlist::Song_Entry &s) {
  return os << "{ id: "<< s.get_id() << ", name: " << s.get_name() << " }";
}

Playlist::Node::Node(const Playlist::Song_Entry& song) {
  _song = song;
  _next = nullptr;
}

Playlist::Node::~Node() {
  Node* _next_holder = _next;
  _next = nullptr;
  _next_holder = nullptr;
  delete _next_holder;
}

Playlist::Song_Entry &Playlist::Node::get_song() { 
  return _song; 
}

Playlist::Node *Playlist::Node::get_next() {
  return _next; 
}

void Playlist::Node::set_song(Playlist::Song_Entry& s) { 
  _song = s; 
}

void Playlist::Node::set_next(Playlist::Node *p) { 
  _next = p; 
}

Playlist::Node *Playlist::Node::insert_next(Playlist::Node *p) {
  p->_next = _next;
  this->_next = p;
  return p;
}
Playlist::Node *Playlist::Node::remove_next() {
  if (_next == nullptr) return this;
  
  if (_next->_next == nullptr) {
    // change tail so that the current node is the tail?
  }
  Node *_local_next_holder = _next;
  _next = _next->_next;
  _local_next_holder->_next = nullptr;
  _local_next_holder = nullptr;
  delete _local_next_holder;

  return this;
}

Playlist::Playlist() {
  Song_Entry _song_entry = Song_Entry(-1, "HEAD");
  _head = new Node(_song_entry);  
  _tail = _head;
  _prev_to_current = _head;

  _size = 0;
}

Playlist::~Playlist() {
  _head = nullptr;
  delete _head;
}

size_t Playlist::get_size() const { 
  return _size; 
}

Playlist::Song_Entry Playlist::get_current_song() const {
  if (this->_prev_to_current->get_next() != nullptr) {
    return this->_prev_to_current->get_next()->get_song();
  } else {
    return this->_head->get_song();
  }
}

Playlist *Playlist::clear() {
  Node* current = _head->get_next();

  current->set_next(nullptr);
  current = nullptr;
  delete current;

  _prev_to_current = _head;
  _tail = _head;

  _head->set_next(nullptr);

  _size = 0;

  return this;
}

Playlist *Playlist::rewind() {
  _prev_to_current = _head;
  return this;
}

Playlist *Playlist::push_back(const Playlist::Song_Entry& s) {
  Node *_prev_to_current_holder = _prev_to_current;
  _prev_to_current = _tail;
  insert_at_cursor(s);
  _prev_to_current = _prev_to_current_holder;
  return this;
}

Playlist *Playlist::push_front(const Playlist::Song_Entry& s) {
  Node *_prev_to_current_holder = _prev_to_current;
  _prev_to_current = _head;
  insert_at_cursor(s);
  _prev_to_current = _prev_to_current_holder;
  return this;
}

Playlist *Playlist::insert_at_cursor(const Playlist::Song_Entry& s) {
  Node* new_song = new Node(s);
  new_song->set_next(_prev_to_current->get_next());
  _prev_to_current->set_next(new_song);
  if (_prev_to_current == _tail) _tail = new_song;
  ++_size;
  return this;
}

Playlist *Playlist::remove_at_cursor() {
  _prev_to_current->set_next(_prev_to_current->get_next()->get_next());
  --_size;
  return this;
}

Playlist *Playlist::advance_cursor() {
  if (_prev_to_current == _tail) return nullptr;
  _prev_to_current = _prev_to_current->get_next();
  return this;
}

Playlist *Playlist::circular_advance_cursor() {
  if (_prev_to_current->get_next() == _tail) _prev_to_current = _head;
  else _prev_to_current = _prev_to_current->get_next();
  return this;
}

Playlist::Song_Entry Playlist::find_by_id(int id) const {
  Node* current = _head->get_next();

  while (current != nullptr) {
    if (current->get_song().get_id() == id) {
      return current->get_song();
    }
    current = current->get_next();
  }
  return this->_head->get_song();
}

Playlist::Song_Entry Playlist::find_by_name(string songName) const {
  Node* current = _head->get_next();

  while (current != nullptr) {
    if (current->get_song().get_name() == songName) {
      return current->get_song();
    }
    current = current->get_next();
  }
  return this->_head->get_song();
}

string Playlist::to_string() const {
    stringstream repr;
    repr << "Playlist: " << _size << " entries." << endl;

    Node* current = _head->get_next();

    for (size_t i = 0; i < 25 && current != nullptr; ++i) {
      repr << "{ id: " << current->get_song().get_id() << ", name: " << current->get_song().get_name() << " }";

      if (current == _prev_to_current) {
        repr << " [P]";
      }

      if (i == _size - 1) {
        repr << " [T]";
      }

      repr << endl;
      current = current->get_next();
    }

    if (_size > 25) {
      repr << "..." << std::endl;
    }

    return repr.str();
}
