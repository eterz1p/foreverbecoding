#pragma once
#include"Tile.h"
#include"enums_id.h"

#include<array>

class Pawn;

class Board {
public:
  Board() 
    : HomeSquares_(createHomeSquares()),
      MainTrack_(createMainTrack()),
      HomeColumns_(createHomeColumns()) {}

  const std::array<std::array<Tile, 4>, 4>& getHomeSquares() const { return HomeSquares_; }
  const std::array<std::array<Tile, 4>, 4>& getHomeColumns() const { return HomeColumns_; }
  const std::array<Tile, 40>& getMainTrack() const { return MainTrack_; }

  Tile* getHomeTile(Pawn* pawn);
  Tile* getStartingTile(Pawn* pawn);
  Tile* getMainTileAt(int index);

  void placePawn(Pawn* pawn, Tile* tile) {
    tile->addPawnPointer(pawn);
  }

  void removePawn(Pawn* pawn, Tile* tile) {
    tile->removePawnPointer(pawn);
  }

private:
  // Board Components
  std::array<std::array<Tile, 4>, 4> HomeSquares_;
  std::array<Tile, 40> MainTrack_;
  std::array<std::array<Tile, 4>, 4> HomeColumns_;

  //Board Construction
  std::array<std::array<Tile, 4>, 4> createHomeSquares();
  std::array<Tile, 40> createMainTrack();
  std::array<std::array<Tile, 4>, 4> createHomeColumns();
};