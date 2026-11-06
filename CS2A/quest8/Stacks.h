// Student ID: 20556164

#ifndef Stacks_h
#define Stacks_h

#include <sstream>
#include <iostream>
#include <vector>

class Stack_Int {
  private:
    std::vector<int> _data;

  public:
    size_t size() const {
      return _data.size();
    }

    bool is_empty() const {
      return _data.empty();
    }

    void push(int val) {
      _data.push_back(val);
    }
    
    int top(bool& success) const {
      if (_data.empty()) {
        success = false;
        return 0;
      } else {
        success = true;
        return _data.back();
      }
    }

    bool pop() {
      if (_data.empty()) return false;
      _data.pop_back();
      return true;
    } 

    bool pop(int& val) {
      if (_data.empty()) {
        return false;
      } else {
        val = _data[_data.size() - 1];
        _data.pop_back();
        return true;
      }
    }

    std::string to_string() const {
      int n = _data.size();
      std::string repr = "Stack (" + std::to_string(n) + " elements):\n"; 
      
      if (n > 10) {
        for (int i = n - 1; i >= n - 10; --i) {
          repr += std::to_string(_data[i]) + "\n";
        }
        repr += "...";
      } else {
        for (int i = 0; i <= n - 1; ++i) {
          repr += std::to_string(_data[i]) + "\n";
        }
      }
      repr += "\nElements, if listed above, are in increasing order of age.";
      return repr;
    } 
    friend class Tests;
};

class Stack_String {
  private:
    std::vector<std::string> _data;

  public:
    size_t size() const {
      return _data.size();
    }

    bool is_empty() const {
      return _data.empty();
    }

    void push(std::string s) {
      _data.push_back(s);
    }
    
    std::string top(bool& success) const {
      if (_data.empty()) {
        success = false;
        return "";
      } else {
        success = true;
        return _data.back();
      }
    }

    bool pop() {
      if (_data.empty()) return false;
      _data.pop_back();
      return true;
    }

    bool pop(std::string& s) {
      if (_data.empty()) {
        return false;
      } else {
        s = _data[_data.size() - 1];
        _data.pop_back();
        return true;
      }
    }

    std::string to_string() const {
      int n = _data.size();
      std::string repr = "Stack (" + std::to_string(n) + " elements):\n"; 
      if (n > 10) {
        for (int i = n - 1; i >= n - 10; --i) {
          repr += _data[i] + "\n";
        }
        repr += "...";
      } else {
        for (int i = 0; i <= n - 1; ++i) {
          repr += _data[i] + "\n";
        }
      }
      repr += "\nElements, if listed above, are in increasing order of age.";
      return repr;
    } 
    friend class Tests;
};

#endif 
