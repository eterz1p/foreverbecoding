#pragma once
#include"enums_id.h"

class Tile;

class Pawn {
public:
  Pawn(id::Number number, id::Color color)
      : Number_(number), Color_(color) {}

  //Getters
  const id::Color getColor() const { return Color_; }
  const id::Number getNumber() const { return Number_; }
  bool isFinished() const;
  bool isBase() const;

  Tile* getCurrentTile() const { return CurrentTile_; }
  int getCurrentTileIndex() const;

  //Setters
  void setCurrentTile(Tile* tile);

private:
  const id::Color Color_;
  const id::Number Number_;
  Tile* CurrentTile_ = nullptr;
  bool finish{ false };
};