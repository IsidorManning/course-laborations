// Student ID: 20556164

#include "Graph.h"

void Graph::make_silly_snake() {
  _nodes.clear();
  _nodes.resize(6);

  add_edge(0, 1, "i-see");
  add_edge(1, 2, "the-silly-snake");
  add_edge(2, 3, "i-be");
  add_edge(3, 4, "you-saw-me");
  add_edge(4, 5, "once-like");
  add_edge(5, 0, "kekule");

}

void Graph::make_mr_sticky() {
  _nodes.clear();
  _nodes.resize(7);

  std::string filler = ".";

  add_edge(0, 1, filler);
  add_edge(1, 2, filler);
  add_edge(1, 3, filler);
  add_edge(1, 4, filler);
  add_edge(4, 5, filler);
  add_edge(4, 6, filler);
}

void Graph::make_driftin_dragonfly() {
  _nodes.clear();
  _nodes.resize(13);

  add_edge(0, 1, "dis-be-me-head");
  add_edge(1, 2, "me");
  add_edge(1, 5, "dis-be-me");
  add_edge(1, 9, "dis-be-me");

  add_edge(2, 3, "long-tail");
  add_edge(3, 4, "be-dis");

  add_edge(5, 6, "front-right");
  add_edge(6, 7, "me-right");
  add_edge(7, 8, "back");
  add_edge(8, 2, "be-dis");

  add_edge(9, 10, "front-left");
  add_edge(10,11, "and-left");
  add_edge(11, 12, "back");
  add_edge(12, 2, "be-dis");
}

void Graph::make_slinky_star() {
  _nodes.clear();
  _nodes.resize(15);

  std::string filler = "-";
  // Be careful, not ".", but "-".

  add_edge(0, 1, filler);
  add_edge(1, 2, filler);

  add_edge(0, 3, filler);
  add_edge(3, 4, filler);

  add_edge(0, 5, filler);
  add_edge(5, 6, filler);

  add_edge(0, 7, filler);
  add_edge(7, 8, filler);

  add_edge(0, 9, filler);
  add_edge(9, 10, filler);

  add_edge(0, 11, filler);
  add_edge(11, 12, filler);

  add_edge(0, 13, filler);
  add_edge(13, 14, filler);
}

void Graph::make_kathy_da_grate() {
  _nodes.clear();
  _nodes.resize(15);

  std::string filler = "-";

  add_edge(0, 1, filler);
  add_edge(1, 2, filler);
  add_edge(2, 3, filler);
  add_edge(3, 4, filler);
  add_edge(4, 0, filler);

  add_edge(0, 5, filler);
  add_edge(5, 6, filler);

  add_edge(1, 7, filler);
  add_edge(7, 8, filler);

  add_edge(2, 9, filler);
  add_edge(9, 10, filler);

  add_edge(3, 11, filler);
  add_edge(11, 12, filler);

  add_edge(4, 13, filler);
  add_edge(13, 14, filler);
}

void Graph::make_dodos_in_space() {
  _nodes.clear();
  _nodes.resize(50);

  for (int i = -1; i < 50; ++i) {
    std::string name = "Yippee-Dodo-#" + std::to_string(i + 1);
    ++i;
    add_edge(i, i + 1, name);
  }
}

void Graph::make_purty_pitcher() {
  _nodes.clear();
  _nodes.resize(25);

  for (size_t i = 0; i <= 25; ++i) {
    add_edge(i, rand() % 10, "#" + std::to_string(i));
  }
}
