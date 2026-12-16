#include"Cursor.h"
#include"ansi.h"
#include<iostream>
#include<algorithm>
namespace Cursor {
  void moveTo(int row, int col) {
    row = std::max(1, row);
    col = std::max(1, col);
    std::cout << Ansi::CSI << row << ';' << col << 'H';
  }
  void moveUp(int lines) {
    lines = std::max(0, lines);
    std::cout << Ansi::CSI << lines << 'A';
  }
  void moveDown(int lines) {
    lines = std::max(0, lines);
    std::cout << Ansi::CSI << lines << 'B';
  }
  void moveRight(int columns) {
    columns = std::max(0, columns);
    std::cout << Ansi::CSI << columns << 'C';
  }
  void moveLeft(int columns) {
    columns = std::max(0, columns);
    std::cout << Ansi::CSI << columns << 'D';
  }

  void save() {
    std::cout << Ansi::CURSOR_SAVE << std::flush;
  }
  void restore() {
    std::cout << Ansi::CURSOR_RESTORE << std::flush;
  }
  void hide() {
    std::cout << Ansi::CURSOR_HIDE << std::flush;
  }
  void show() {
    std::cout << Ansi::CURSOR_SHOW << std::flush;
  }
}
