#pragma once
#include"enums.h"
#include<vector>

class Pawn;

class Tile {
public:
  Tile() = default; // default needed for std::array tile initialization
  Tile(int number, Game::Location loc)
    : index(number), location(loc), state(State::EMPTY) {}

  enum class State {
    EMPTY,
    OCCUPIED_SINGLE,
    BLOCKED
  };

  void addPawn(Pawn* pawn);
  void removePawn(Pawn* pawn);

  int getIndex() const { return index; }
  State getState() const { return state; }
  Game::Location getLocation() const { return location; }
  const std::vector<Pawn*>& getPawns() const { return pawnsOnTile; }

private:
  int index = 0;
  State state = State::EMPTY;
  Game::Location location = Game::Location::MAIN_TRACK;
  std::vector<Pawn*> pawnsOnTile{};

  void updateState();
};


