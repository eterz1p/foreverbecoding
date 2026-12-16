#include"Board.h"
#include"Tile.h"
#include"Pawn.h"
#include"enums_id.h"

#include<array>
#include<unordered_map>

//===================BOARD CONSTRUCTORS==========================
std::array<std::array<Tile, 4>, 4> Board::createHomeSquares() {
  std::array<std::array<Tile, 4>, 4> brd;
  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 4; ++j) {
      brd[i][j] = Tile(j, id::Location::HOME_SQUARE);
    }
  }
  return brd;
}

std::array<std::array<Tile, 4>, 4> Board::createHomeColumns() {
  std::array<std::array<Tile, 4>, 4> brd;
  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 4; ++j) {
      id::Location loc = id::Location::HOME_COLUMN;
      brd[i][j] = Tile(j, loc);
    }
  }
  return brd;
}

std::array<Tile, 40> Board::createMainTrack() {
  std::array<Tile, 40> brd;
  for (int i = 0; i < 40; ++i) {
    brd[i] = Tile(i, id::Location::MAIN_TRACK);
  }
  return brd;
}
//================================================================

Tile* Board::getHomeTile(Pawn* pawn) {
  int teamIdx = static_cast<int>(pawn->getColor());
  int tileIdx = static_cast<int>(pawn->getNumber());
  return &HomeSquares_[teamIdx][tileIdx];
}

Tile* Board::getStartingTile(Pawn* pawn)
{
  static std::unordered_map<id::Color, int> StartingTiles
  {
  {id::Color::BLUE, 0},
  {id::Color::RED, 10},
  {id::Color::GREEN, 20},
  {id::Color::YELLOW, 30}
  };

  int tileIdx = StartingTiles.at(pawn->getColor());
  return &MainTrack_[tileIdx];
}

Tile* Board::getMainTileAt(int index) {
  if (index < 0 || index > 39) {
    return nullptr;
  }
  return &MainTrack_[index];
}