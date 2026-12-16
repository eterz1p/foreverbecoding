#pragma once
#include<string>
#include<vector>
#include"token.h"

class Player {
private:

  std::vector<Token> tokens;
  std::string color{};
  int selectedTokenId = { 0 }; // not selected
  int id{};

  // === Helper/Constructor functions ===
  void setColor(int player_id);
  bool tokenAvailable(int tokenId) const;

public:

  // === Constructor ===
  Player(int player_id) : id(player_id) {
    setColor(player_id);
    for (int i = 0; i < 4; ++i) {
      tokens.emplace_back(this, i);
    }
  };

  // === Public helper functions ===
  int getId() const;
  int getSelectedTokenId() const;
  std::string getColor() const;

  // === Player Actions ===
  void changeSelectedToken(int new_tokenId);
  void moveToken(int numberOfSteps);

  // === Token Menagment ===
  void finishToken();

  // === dev functions(probably temp) ===
  void coutTokens() const;

};