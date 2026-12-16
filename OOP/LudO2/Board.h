#pragma once
#include"Tile.h"
#include"enums.h"
#include<array>
#include<unordered_map>

class Pawn;

class Board {
public:
  Board()
    : bases(createBases()),
      mainTrack(createMainTrack()),
      columns(createColumns()) {}

  const std::array<std::array<Tile, 4>, 4>& getBases() const { return bases; }
  const std::array<std::array<Tile, 4>, 4>& getColumns() const { return columns; }
  const std::array<Tile, 40>& getMainTrack() const { return mainTrack; }

  Tile* getHomeTile(Pawn* pawn);
  Tile* getStartingTile(Pawn* pawn);
  Tile* getMainTileAt(int index);

private:

  static inline const std::unordered_map<Game::Color, int> baseExits{
    {Game::Color::BLUE, 0},
    {Game::Color::RED, 10},
    {Game::Color::GREEN, 20},
    {Game::Color::YELLOW, 30}
  };

  std::array<std::array<Tile, 4>, 4> bases;
  std::array<Tile, 40> mainTrack;
  std::array<std::array<Tile, 4>, 4> columns;

  std::array<std::array<Tile, 4>, 4> createBases();
  std::array<Tile, 40> createMainTrack();
  std::array<std::array<Tile, 4>, 4> createColumns();
};


