#include"Pawn.h"
#include"Player.h"
#include <iostream>

// Getters
std::string Pawn::getOwnerColor() const { return owner->getColor(); }
int Pawn::getOwnerId() const { return owner->getId(); }

// Setters
void Pawn::setState(PawnState newState) {
  if (state == newState) {
    return;
  }
  state = newState;
}

// Main
void Pawn::reset() {
  state = PawnState::HOME;
}

// Helpers
void Pawn::coutInfo() const
{
  std::cout
    << "Pawn Id: " << getId() << '\n'
    << "Owner Color: " << getOwnerColor() << '\n'
    << "Owner memory adress: " << owner << '\n';
}
