// Student ID: 20556164

#include <string>
#include <vector>
#include <sstream>

#ifndef GRAPH_H
#define GRAPH_H

class Graph {
protected:
  struct Edge {
    int _dst;
    std::string _tag;
    Edge(int dst = -1, std::string tag = "") : _dst(dst), _tag(tag) {}
  };
  
  std::vector<std::vector<Edge> > _nodes;

  // Suggested private helpers. Not tested.
  void add_edge(int src, int dst, std::string tag) { _nodes[src].emplace_back(dst, tag); }

public:
  void make_silly_snake();
  void make_mr_sticky();
  void make_driftin_dragonfly();
  void make_slinky_star();
  void make_kathy_da_grate();
  void make_dodos_in_space();
  void make_purty_pitcher();

  friend class Tests; 
};
#endif
