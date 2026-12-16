#pragma once
#include"enums.h"

class Tile;

class Pawn {
public:
  Pawn(Game::Number num, Game::Color col)
    : number(num), color(col) {}

  const Game::Color getColor() const { return color; }
  const Game::Number getNumber() const { return number; }
  bool hasFinished() const { return finished; }
  Tile* getTile() const { return currentTile; }
  void setTile(Tile* tile);

private:
  const Game::Color color;
  const Game::Number number;
  Tile* currentTile = nullptr;
  bool finished = false;
};

