#pragma once
#include<vector>
#include<string>
class Owner;

class Board {
private:

  struct Tile {

  };

  struct Pawn {
    std::string color{};
  };

  std::vector<Pawn> Pawns;

public:

  Board(const std::vector<Owner>& owners);

};