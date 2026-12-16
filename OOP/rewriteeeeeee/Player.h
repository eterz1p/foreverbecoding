#pragma once
#include"types_id.h"
#include"Pawn.h"

#include<vector>

class Player {
public:
  Player(id::Number number, id::Color color);

  //Getters
  const id::Number getNumber() const { return Number_; }
  const id::Color getColor() const { return Color_; }
  const std::vector<Pawn>& getPawnsConst() const { return Pawns_; }
  const bool isCurrent() const { return isCurrent_; }
  int getSelectedPawnId() const { return selectedPawnId_; }
  std::vector<Pawn>& getPawns() { return Pawns_; }

  //Actions
  void changeSelectedPawn(int newSelectionId);

  void setAsWaiting() { isCurrent_ = false; }
  void setAsCurrent() { isCurrent_ = true; }

private:
  id::Number Number_{};
  id::Color Color_{};
  std::vector<Pawn> Pawns_;
  int selectedPawnId_{ 0 };
  bool isCurrent_{ false }; //hmmmm

  //Helpers
  bool pawnAvailableForSelection(int newSelectionId);
};