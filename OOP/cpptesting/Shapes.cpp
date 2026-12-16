#include"Shapes.h"
#include"Cursor.h"
#include<iostream>
#include<algorithm>

void Draw::rect(int width, int height, char filling) {
  width = std::max(1, width);
  height = std::max(1, height);

  for (int y = 1; y <= height; ++y) {
    for (int x = 1; x <= width; ++x) {
      std::cout << filling;
    }
    Cursor::moveLeft(width);
    Cursor::moveDown(1);
  }
}
