#include"token.h"

// === State menagment === 
Token::TokenState Token::getState() const {
  return state;
}

void Token::setAsFinished() {
  state = TokenState::Finished;
}

void Token::setAsActive() {
  state = TokenState::Active;
}
void Token::setAsBase() {
  state = TokenState::Base;
}
void Token::setAsHome() {
  state = TokenState::Home;
}

Player* Token::getOwner() const {
  return owner;
}

int Token::getId() const {
  return id;
}

void Token::incrementMove() {
  switch (state) {
  case TokenState::Active:
    ++trackPos;
    break;
  case TokenState::Base:
    ++basePos;
    break;
  default:
    break;
  }
}