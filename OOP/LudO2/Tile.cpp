#include "Tile.h"

void Tile::updateState() {
  if (pawnsOnTile.empty()) {
    state = State::EMPTY;
  }
  else if (pawnsOnTile.size() == 1) {
    state = State::OCCUPIED_SINGLE;
  }
  else {
    state = State::BLOCKED;
  }
}

void Tile::addPawn(Pawn* pawn) {
  pawnsOnTile.push_back(pawn);
  updateState();
}

void Tile::removePawn(Pawn* pawn) {
  std::vector<Pawn*>::iterator it = std::find(pawnsOnTile.begin(), pawnsOnTile.end(), pawn);
  if (it != pawnsOnTile.end()) {
    pawnsOnTile.erase(it);
    updateState();
  }
}