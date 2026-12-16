#pragma once
#include"enums_id.h"

#include<vector>

class Pawn;

class Tile {
public:
  Tile() = default;
  Tile(int number, id::Location location) 
      : TileIndex_(number), TileType_(location) {}

  void addPawnPointer(Pawn* pawn);
  void removePawnPointer(Pawn* pawn);

  const id::Location getLocationType() const { return TileType_; }
  const int getIndex() const { return TileIndex_; }
  bool isEmpty() const { return PawnsOnTile_.size() == 0; }
  const std::vector<Pawn*>& getPawns() const { return PawnsOnTile_; }

  bool containsOnePawn() const { return PawnsOnTile_.size() == 1; }
  bool containsTwoPawns() const { return PawnsOnTile_.size() == 2; }

private:
  int TileIndex_{};
  id::Location TileType_ = id::Location::DEFAULT_VALUE;
  std::vector<Pawn*> PawnsOnTile_{};
};