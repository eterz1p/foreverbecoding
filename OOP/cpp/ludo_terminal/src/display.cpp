#include"display.h"
#include"termcolor.hpp"
#include <iostream>

Display::Display() {
  // creates 2d matrix of cells designed to contain symbol and color info.
  for (int i = 0; i < 11; ++i) {
    for (int j = 0; j < 11; ++j) {
      cell_board[i][j] = char_to_cell_encode.at(template_char_board[i][j]);
    }
  }
}

void Display::Board() {
  for (const auto& row : cell_board) {
    for (const auto& cell : row) {
      std::string color = intToColor.at(cell.color);
      if (color == "blue") {
        std::cout << termcolor::blue;
      }
      else if (color == "red") {
        std::cout << termcolor::red;
      }
      else if (color == "green") {
        std::cout << termcolor::green;
      }
      else if (color == "yellow") {
        std::cout << termcolor::yellow;
      }
      std::cout << intToSymbol.at(cell.symbol) << termcolor::reset;
    }
    std::cout << '\n';
  }
}