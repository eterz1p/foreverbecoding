#include"Player.h"
#include"types_id.h"

#include<cstdint>

// CONSTRUCTOR

Player::Player(id::Number number, id::Color color)
  : Number_(number), Color_(color) {
  for (int8_t i = 0; i < 4; ++i) {
    Pawns_.emplace_back(i, color, number);
  }
}

/* ======================== PUBLIC ======================== */

// Actions

void Player::changeSelectedPawn(int newSelectionId) {
  if (pawnAvailableForSelection(newSelectionId)) {
    selectedPawnId_ = newSelectionId;
  }
}

/* ======================== PRIVATE ======================== */

// Helpers

bool Player::pawnAvailableForSelection(int newSelectionId) {
  if (newSelectionId < 0 || newSelectionId >= 4) {
    return false;
  }
  else if (Pawns_[newSelectionId].getLocation() == Brd::Location::FINISHED) {
    return false;
  }
  return true;
}