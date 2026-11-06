// Student ID: 20556164

#include <sstream>

using namespace std;

#ifndef Playlist_h
#define Playlist_h

class Playlist {
public:

  class Song_Entry {
  private:
    int _id;
    string _name;
    
  public:
    Song_Entry(int id = 0, string name = "Unnamed");

    int get_id() const;
    string get_name() const;

    bool set_id(int id);
    bool set_name(string name);

    bool operator==(const Song_Entry& that);
    bool operator!=(const Song_Entry& that); 
    friend ostream& operator<<(ostream& os, const Song_Entry& s);

    friend class Tests; // Don't remove this line
  };

private:
  class Node {
  private:
    Song_Entry _song;
    Node *_next;

  public:
    Node(const Song_Entry& song = Song_Entry());
    ~Node(); // Do not do recursive free

    Song_Entry& get_song();
    Node *get_next();
    void set_song(Song_Entry& s);
    void set_next(Node *p);
    Node *insert_next(Node *p);
    Node *remove_next();

    friend class Tests; // Don't remove this line
  };

private:
  Node *_head, *_tail, *_prev_to_current;
  size_t _size;

public:
  Playlist();
  ~Playlist();

  size_t get_size() const;
  Song_Entry get_current_song() const;
  // The following return "this" on success, null on failure. See the spec
  // for why.
  Playlist *clear();
  Playlist *rewind();
  Playlist *push_back(const Song_Entry& s);
  Playlist *push_front(const Song_Entry& s);
  Playlist *insert_at_cursor(const Song_Entry& s);
  Playlist *remove_at_cursor();
  Playlist *advance_cursor();
  Playlist *circular_advance_cursor();
  // The following return the target payload (or sentinel) reference on success
  Song_Entry find_by_id(int id) const;
  Song_Entry find_by_name(string songName) const;
  string to_string() const;

  friend class Tests; // Don't remove this line
};
#endif