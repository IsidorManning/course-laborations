#include <sstream>
#include <iostream>
#include "Playlist.cpp"

int main() {
  Playlist playlist = Playlist();

  for (int i = 0; i < 100; ++i) {
    Playlist::Song_Entry song = Playlist::Song_Entry(i, to_string(i));
    playlist.insert_at_cursor(song);
  }
  std::cout << playlist.to_string();

  return 0;
}

