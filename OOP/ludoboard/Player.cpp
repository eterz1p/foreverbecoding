#include<iostream>
#include"Player.h"
#include"Pawn.h"

// Pawns
void Player::createPawns() {
  for (int i = 1; i <= 4; ++i) {
    Pawn p(i, this);
    pawns.push_back(p);
  }
}

void Player::resetPawns() {
  for (auto& pawn : pawns) {
    pawn.reset();
  }
}

// Setters
void Player::setColor(const std::string& new_color) {
  color = new_color;
}


// Helpers
void Player::coutPawnInfo() const {
  std::cout
    << "PlayerID owning pieces: " << getId() << '\n';
  for (const auto& pawn : pawns) {
    pawn.coutInfo();
  }
}

