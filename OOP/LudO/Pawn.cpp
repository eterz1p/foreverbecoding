#include"Pawn.h"
#include"Tile.h"
#include"enums_id.h"


bool Pawn::isFinished() const {
  return finish;
}

bool Pawn::isBase() const {
  return CurrentTile_->getLocationType() == id::Location::HOME_SQUARE;
}

int Pawn::getCurrentTileIndex() const {
  if (CurrentTile_) {
    return CurrentTile_->getIndex();
  }
  return -1; //-1 means something went wrong!
}

void Pawn::setCurrentTile(Tile* tile) {
  if (tile) {
    CurrentTile_ = tile;
  }
}