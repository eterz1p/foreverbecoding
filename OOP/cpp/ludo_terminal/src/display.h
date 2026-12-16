#pragma once
#include<string>
#include<array>
#include<unordered_map>

class Display {
private:

  struct Cell {
    uint8_t color;
    uint8_t symbol;
  };

  const std::unordered_map<char, Cell> char_to_cell_encode = {
    // {'template_char_board', {color, symbol}}
    {' ', {4, 0}},
    {'f', {4, 4}},

    {'b', {0, 1}},
    {'r', {1, 1}},
    {'g', {2, 1}},
    {'y', {3, 1}},

    {'0', {0, 2}},
    {'1', {1, 2}},
    {'2', {2, 2}},
    {'3', {3, 2}},

    {'z', {0, 3}},
    {'x', {1, 3}},
    {'c', {2, 3}},
    {'v', {3, 3}},
  };

  const std::array<std::array<char, 11>, 11> template_char_board{ {
    {'r', 'r', 'r', 'r', ' ', ' ', ' ', 'g', 'g', 'g', 'g'},
    {'r', ' ', ' ', 'r', ' ', '2', 'c', 'g', ' ', ' ', 'g'},
    {'r', ' ', ' ', 'r', ' ', '2', ' ', 'g', ' ', ' ', 'g'},
    {'r', 'r', 'r', 'r', ' ', '2', ' ', 'g', 'g', 'g', 'g'},
    {' ', 'x', ' ', ' ', ' ', '2', ' ', ' ', ' ', ' ', ' '},
    {' ', '1', '1', '1', '1', 'f', '3', '3', '3', '3', ' '},
    {' ', ' ', ' ', ' ', ' ', '0', ' ', ' ', ' ', 'v', ' '},
    {'b', 'b', 'b', 'b', ' ', '0', ' ', 'y', 'y', 'y', 'y'},
    {'b', ' ', ' ', 'b', ' ', '0', ' ', 'y', ' ', ' ', 'y'},
    {'b', ' ', ' ', 'b', 'z', '0', ' ', 'y', ' ', ' ', 'y'},
    {'b', 'b', 'b', 'b', ' ', ' ', ' ', 'y', 'y', 'y', 'y'}
    } };

  const std::unordered_map<int, std::string> intToSymbol = {
    {0, "[ ]"}, // empty
    {1, "[X]"}, // cosmetic
    {2, "[#]"}, // base
    {3, "[S]"}, // start
    {4, "[@]"}, // final
    {5, "[O]"}, // one pawn
    {6, "[%]"}, // two pawns
  };

  const std::unordered_map<int, std::string> intToColor = {
    {0, "blue"},
    {1, "red"},
    {2, "green"},
    {3, "yellow"},
    {4, "none"},
  };

  std::array<std::array<Cell, 11>, 11> cell_board;

public:

  Display();
  void Board();

};