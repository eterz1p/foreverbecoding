#pragma once
#include<vector>

class Player;
class Pawn;

struct Tile
{
  enum class TileType { HOME, BASE, TRACK, META };
  enum class TileState { EMPTY, SAFE, OCCUPIED, BLOCKED };
  TileType type;
  TileState state;
};


class Board
{
public:
  Board(const std::vector<const Pawn*>& pwn_ptr) : PawnsPtr(pwn_ptr) {}
  std::vector<const Pawn*> PawnsPtr;
private:
  std::vector<Tile> MainTrack;
protected:
};

