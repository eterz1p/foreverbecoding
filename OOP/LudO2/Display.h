#pragma once
#include<array>
#include<string>
#include<string_view>

class Board;
class Tile;
class Player;
class Pawn;

namespace GameObject {
  std::string drawPawn(const Pawn* pawn);
  std::string drawPlayer(const Player& player);
}

class BoardTextDisplay {
public:
  void drawBoard(const Board& board);
private:
  void drawBases(const std::array<std::array<Tile, 4>, 4>& bases);
  void drawColumns(const std::array<std::array<Tile, 4>, 4>& columns);
  void drawTrack(const std::array<Tile, 40>& track);
  void drawTile(const Tile& tile);
};

class HudInfo {
public:
  void drawHud(const Player& player);
private:
};

class Log {
public:
  void out(std::string_view msg);
private:
};

class Display {
public:
  void render(const Board& board, const Player& player);
  void sendLog(std::string_view msg);
private:

  struct Layout {
    int x;
    int y;
    int width;
    int height;
  };

  BoardTextDisplay text_board;
  HudInfo hud;
  Log log;


};

