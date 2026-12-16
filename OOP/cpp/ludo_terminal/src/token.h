#pragma once
class Player;

class Token {
private:
  Player* owner;
  int id{};
  int homePos{};
  int trackPos{};
  int basePos{};

public:
  Token(Player* owner_ptr, int token_id) : owner(owner_ptr), id(token_id) {};

  enum class TokenState { Home, Active, Base, Finished };
  TokenState state{ TokenState::Home };

  // === State menagment === 
  TokenState getState() const;
  void setAsFinished();
  void setAsActive();
  void setAsBase();
  void setAsHome();

  // === Getters ===

  Player* getOwner() const;
  int getId() const;
  void incrementMove(); 

};