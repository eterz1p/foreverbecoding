#pragma once

namespace Cursor {
  void moveTo(int row, int col);
  void moveUp(int lines);
  void moveDown(int lines);
  void moveRight(int columns);
  void moveLeft(int columns);

  void save();
  void restore();
  void hide();
  void show();
}
