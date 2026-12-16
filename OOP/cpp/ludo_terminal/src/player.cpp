#include"player.h"
#include<string>
#include<algorithm>

// maybe temp includes
#include<iostream>


// === Player Information ===
int Player::getId() const {
  return id;
}

int Player::getSelectedTokenId() const {
  return selectedTokenId;
}

std::string Player::getColor() const {
  return color;
}

void Player::setColor(int player_id) {
  switch (player_id) {
  case 0:
    color = "blue";
    break;
  case 1:
    color = "red";
    break;
  case 2:
    color = "green";
    break;
  case 3:
    color = "yellow";
    break;
  default:
    color = "unknown";
    break;
  }
}

// === Player Actions ===
void Player::moveToken(int numberOfSteps) {
  numberOfSteps;
}

void Player::changeSelectedToken(int new_tokenId) {
  if (new_tokenId == selectedTokenId) {
    std::cout << "Already selected token";
    return;
  }
  if (tokenAvailable(new_tokenId)) {
    selectedTokenId = new_tokenId;
  }
}

// === Token Menagment ===
void Player::finishToken() {
  for (auto& token : tokens) {
    if (token.getId() == getSelectedTokenId()) {
      token.setAsFinished();
    }
  }
}

bool Player::tokenAvailable(int tokenId) const {
  for (const auto& token : tokens) {
    if (token.getId() == tokenId && token.getState() != Token::TokenState::Finished) {
      return true;
    }
  }
  return false;
}

// === dev functions(probably temp) ===
void Player::coutTokens() const {
  std::cout << "Number of tokens: " << tokens.size() << '\n' << "ID's: ";
  for (const auto& token : tokens) {
    std::cout << token.getId() << ' ';
  }
}
