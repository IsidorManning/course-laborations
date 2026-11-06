// Student ID: 20556164

#include <iostream>
#include "Shapes.h"
#include <vector>
#include <sstream>


Screen::Screen(size_t w, size_t h) {
  _w = w;
  _h = h;
  // Resize the vector to have h rows
  _pix.resize(_h);

  // For each row, resize it to have w columns and initialize each element to a default value (e.g., ' ')
  for (size_t i = 0; i < h; ++i) {
    _pix[i].resize(_w);
  }
}

void Screen::fill(char c) {
  for (size_t i = 0; i < _h; ++i) {
    for (size_t j = 0; j < _w; ++j) {
      _pix[i][j] = c;
    }
  }
}

std::string Screen::to_string() const {
  std::stringstream repr;

  for (size_t row_index = _h; row_index > 0; --row_index) {
    for (size_t i = 0; i < _w; ++i) {
      repr << _pix[row_index - 1][i];
    }
    repr << std::endl;
  }
  return repr.str();
}

bool Point::draw(Screen &screen, char c) { 
    // Check if the point falls within the screen's boundaries
    if ((_x < screen.get_w()) && (_y < screen.get_h())) {
      // Access the _pix vector using the getters and update the character at the corresponding location
      std::vector<std::vector<char>>& _pixels = screen.get_pix();
      _pixels[_y][_x] = c;

      return true;
    }
    return false;
}

bool Line::draw_by_x(Screen &scr, char ch, size_t x1, size_t y1, size_t x2, size_t y2) {
  // this next line ensures that the line to be drawn is always
  // drawn from left to right. 
  if (x1 > x2) return draw_by_x(scr, ch, x2, y2, x1, y1);

  // calculate the vertical distance between the start point
  // and the terminal point.
  double delta_y = ((double) y2 - y1) / ((double) x2 - x1);

  // "contained" is used to keep track of whether the entire
  // line is contained within the screen.
  bool contained = true;

  // initilize "x" and "y" since we will use these start values
  // in the loop
  double x = x1, y = y1;

  // We use a loop to iterate along the x-axis from "x1" to "x2".
  while (x <= x2) {
    // For each pixel, we update the corresponding pixel at location
    // (x, y) with the character, "ch". We use the draw function here.
    contained &= Point((size_t) x, (size_t) y).draw(scr, ch);

    // Next we increment the "x" coordinate by 1 so that we move on 
    // to the next pixel.
    x++;
    // We also adjust the calculated slope here so that we can draw 
    // a slanted line on the screen.
    y += delta_y;
  }
  return contained;
}

bool Line::draw_by_y(Screen &scr, char ch, size_t x1, size_t y1, size_t x2, size_t y2) {
  // this next line ensures that the line to be drawn is always
  // drawn from bottom to top. 
  if (y1 > y2) return draw_by_y(scr, ch, x2, y2, x1, y1);

  // calculate the horizontal distance between the start point
  // and the terminal point.
  double delta_x = ((double) x2 - x1) / ((double) y2 - y1);

  // "contained" is used to keep track of whether the entire
  // line is contained within the screen.
  bool contained = true;

  // initilize "x" and "y" since we will use these start values
  // in the loop
  double x = x1, y = y1;

  // We use a loop to iterate along the x-axis from "y1" to "y2".
  while (y <= y2) {
    // For each pixel, we update the corresponding pixel at location
    // (x, y) with the character, "ch". We use the draw function here.
    contained &= Point((size_t) x, (size_t) y).draw(scr, ch);

    // Next we increment the "y" coordinate by 1 so that we move on 
    // to the next pixel.
    y++;
    // We also adjust the calculated slope here so that we can draw 
    // a slanted line on the screen.
    x += delta_x;
  }
  return contained;
}

bool Line::draw(Screen &screen, char c) {
  size_t width = std::abs(static_cast<int>(_x2) - static_cast<int>(_x1)) + 1;
  size_t height = std::abs(static_cast<int>(_y2) - static_cast<int>(_y1)) + 1;

  if (width >= height) return draw_by_x(screen, c, _x1, _y1, _x2, _y2);
  else return draw_by_y(screen, c, _x1, _y1, _x2, _y2);
  
}

bool Quadrilateral::draw(Screen &screen, char c) {
  bool success = true;

  success &= Line(_x1, _y1, _x2, _y2).draw(screen, c);
  success &= Line(_x2, _y2, _x3, _y3).draw(screen, c);
  success &= Line(_x3, _y3, _x4, _y4).draw(screen, c);
  success &= Line(_x4, _y4, _x1, _y1).draw(screen, c);

  return success;
}

Stick_Man::Stick_Man(size_t x, size_t y, size_t w, size_t h) {
  _parts.clear();

  if (h == 1 || h == 0) h = DEFAULT_H;
  if (w == 1 || w == 0) w = DEFAULT_W;

  _x = x; _y = y;
  _w = w; _h = h; 

  // Head 
  Upright_Rectangle *head = new Upright_Rectangle(x, y+h/2, x+w-1, y+h-1);
  _parts.push_back(head);

  // Torso
  Line *torso = new Line(x+w/2, y+h /2, x+w/2, y+h/4);
  _parts.push_back(torso);

  // left arm
  Line *left_arm = new Line(x+w/2, y+h/2, x+w/4, y+h/4);
  _parts.push_back(left_arm);

  // right arm
  Line *right_arm = new Line(x+w/2, y+h/2, x+3*w/4, y+h/4);
  _parts.push_back(right_arm);

  // left leg
  Line *left_leg = new Line(x+w/2, y+h/4, x, y);
  _parts.push_back(left_leg);

  // right leg
  Line *right_leg = new Line(x+w/2, y+h/4, x+w-1, y);
  _parts.push_back(right_leg);
}

bool Stick_Man::draw(Screen &screen, char c) {
  bool success = true;

  std::vector<Shape *> parts = get_parts();

  for (size_t i = 0; i < parts.size(); ++i) 
    success &= parts[i]->draw(screen, c);

  return success;
}

Stick_Man::~Stick_Man() {
  std::vector<Shape *> parts = get_parts();

  for (size_t i = 0; i < parts.size(); ++i) {
    Shape* part_temp = parts[i];
    part_temp = nullptr;
    delete part_temp;
  }
}