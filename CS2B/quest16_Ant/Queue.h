// Student ID: 20556164

#include <string>
#include <vector>
#include <sstream>

#ifndef QUEUE_H
#define QUEUE_H

template<typename T>
class Queue {
private:
  std::vector<T> _data;
  size_t _head, _tail;
  static T _sentinel;

public:
  static const int MAX_DISP_ELEMS = 100;
  Queue(size_t size);

  static void set_sentinel(const T& elem) { _sentinel = elem; }
  static T get_sentinel() { return _sentinel; }

  bool is_empty() const { return (_head == _tail); }
  size_t size() const { return (_tail - _head + _data.size()) % _data.size(); }
  void resize(size_t size);

  const T& peek() const;
  bool dequeue();
  bool enqueue(const T& elem);

  std::string to_string(size_t limit = MAX_DISP_ELEMS) const;

  friend class Tests;
};
template <typename T> T Queue<T>::_sentinel = T();

template <typename T> 
Queue<T>::Queue(size_t size) {
  _data.resize(size + 1);

  _head = 0;  
  _tail = 0;
}

template<class T> 
const T &Queue<T>::peek() const {
  if (is_empty()) return _sentinel;

  return _data[_head];
}

template<class T> 
bool Queue<T>::enqueue(const T& elem) {
  if (_head == (_tail + 1) % _data.size()) return false;

  // Insert element at the end of the queue
  _data[_tail] = elem;
  ++_tail;

  return true;
}

template<class T> 
bool Queue<T>::dequeue() {
  if (is_empty()) return false;

  // Remove (mark as removed) the front element of the queue
  _data[_head] = 0;
  ++_head;
  // _head = (_head + 1) % _data.size(); completelly fucked it up . why?
  // This made it so that you couldnt pass resize down!!!
  return true;
}

template<class T> 
void Queue<T>::resize(size_t size) {
  Queue new_queue(size);

  while (!(is_empty())) {
    T front_element = peek();

    new_queue.enqueue(front_element);
    dequeue();
  }
  // Update the current instance's state to match the new_queue
  _data = new_queue._data;
  _head = new_queue._head;
  _tail = new_queue._tail;
}

template <class T>
void popalot(Queue<T>& q) { 
  while (!q.is_empty()) {
    q.dequeue();
  }
}

template<class T> std::string Queue<T>::to_string(size_t limit) const {
  std::stringstream repr;
  repr << "# Queue - size = " << size() << std::endl << "data :";

  if (size() == 0) {
    repr << std::endl;
    return repr.str();
  }
  
  repr << " "; 
  for (size_t i = 0; i < limit; ++i) {
    if (i == limit) repr << _data[i] << std::endl;
    else repr << _data[i] << " ";
  }

  if (size() > limit) repr << " " << "...";

  return repr.str();
}
#endif
