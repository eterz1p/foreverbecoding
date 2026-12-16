#include "Tile.h"
#include"enums_id.h"

#include<algorithm>
#include<vector>

void Tile::addPawnPointer(Pawn* pawn) {
  PawnsOnTile_.push_back(pawn);
}

void Tile::removePawnPointer(Pawn* pawn) {
  std::vector<Pawn*>::iterator it = std::find(PawnsOnTile_.begin(), PawnsOnTile_.end(), pawn);
  if (it != PawnsOnTile_.end()) {
    PawnsOnTile_.erase(it);
  }
}