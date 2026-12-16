#pragma once
#include"enums_id.h"
#include"Pawn.h"

#include"Utils.h"
#include <iostream>

class Pawn;

class Player {
public:
  Player(id::Number number, id::Color color)
    : number_(number),
      color_(color),
      selectedPawn_(nullptr),
      hasWon_(false) {}
  ~Player() = default;

  id::Number getNumber() const { return number_; }
  id::Color getColor() const { return color_; }
  bool hasPlayerWon() const { return hasWon_; }

  Pawn* getSelectedPawn() const { return selectedPawn_; }
  void selectPawn(Pawn* pawn) { selectedPawn_ = pawn; }

  void setWin() { hasWon_ = true; }

private:
  id::Color color_;
  id::Number number_;
  Pawn* selectedPawn_;
  bool hasWon_;
};