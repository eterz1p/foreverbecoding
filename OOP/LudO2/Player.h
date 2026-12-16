#pragma once
#include"enums.h"

class Pawn;

class Player {
public:
  Player(Game::Number num, Game::Color col)
    : number(num), color(col) {}

  Game::Number getNumber() const { return number; }
  Game::Color getColor() const { return color; }

  void setSelectedPawn(Pawn* pawn) { selectedPawn = pawn; }
  Pawn* getSelectedPawn() const { return selectedPawn; }

private:
  Game::Color color;
  Game::Number number;
  Pawn* selectedPawn = nullptr;
  bool hasWon = false;
};