#include"Board.h"
#include"Pawn.h"
#include"enums.h"
#include<array>

Tile* Board::getHomeTile(Pawn* pawn) {
  int teamIdx = static_cast<int>(pawn->getColor());
  int tileIdx = static_cast<int>(pawn->getNumber());
  return &bases[teamIdx][tileIdx];
}

Tile* Board::getStartingTile(Pawn* pawn) {
  int tileIdx = baseExits.at(pawn->getColor());
  return &mainTrack[tileIdx];
}

Tile* Board::getMainTileAt(int index) {
  if (index < 0 || index > 39) {
    return nullptr;
  }
  return &mainTrack[index];
}

std::array<std::array<Tile, 4>, 4> Board::createBases() {
  std::array<std::array<Tile, 4>, 4> result;
  for (int color = 0; color < 4; ++color) {
    for (int position = 0; position < 4; ++position) {
      result[color][position] = Tile(position, Game::Location::BASE_SQUARE);
    }
  }
  return result;
}

std::array<Tile, 40> Board::createMainTrack() {
  std::array<Tile, 40> track;
  for (int position = 0; position < 40; ++position) {
    track[position] = Tile(position, Game::Location::MAIN_TRACK);
  }
  return track;
}

std::array<std::array<Tile, 4>, 4> Board::createColumns() {
  std::array<std::array<Tile, 4>, 4> result;
  for (int color = 0; color < 4; ++color) {
    for (int position = 0; position < 4; ++position) {
      result[color][position] = Tile(position, Game::Location::HOME_COLUMN);
    }
  }
  return result;
}

