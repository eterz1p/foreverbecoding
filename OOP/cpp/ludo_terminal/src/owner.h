#pragma once
#include<string>
class Owner {
private:

  std::string color{};
  int selectedTokenId = { 0 };
  int id{};

  // === Helper Functions === 
  void setColor(int player_id);

public:
  Owner(int owner_id) : id(owner_id) {
    setColor(owner_id);
  };

};