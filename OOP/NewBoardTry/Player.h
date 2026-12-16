#pragma once
#include<vector>
#include"Pawn.h"
#include"Utils.h"

#include<iostream>

class Player
{
public:

  Player(Utils::Colors color) : Color(color) {
    for (int i = 0; i < 4; ++i) {
      Pawns.emplace_back(Color, i);
    }
  }

  const std::vector<Pawn>& getPawns() const { return Pawns; }
  std::vector<Pawn>& getNonConstPawns() { return Pawns; }
  Utils::Colors getColor() const { return Color; }

  Pawn* getSelectedPawn() {
    return &Pawns[selectedPawnId];
  }

  void changeSelectedPawn(int new_selection_id) {
    if (new_selection_id >= 0 && new_selection_id < Pawns.size()) {
      selectedPawnId = new_selection_id;
    }
  }

private:

  Utils::Colors Color;
  std::vector<Pawn> Pawns;
  int selectedPawnId{ 0 };

};

