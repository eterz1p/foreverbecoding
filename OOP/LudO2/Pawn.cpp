#include "Pawn.h"

void Pawn::setTile(Tile* tile) {
  if (tile) {
    currentTile = tile;
  }
}
