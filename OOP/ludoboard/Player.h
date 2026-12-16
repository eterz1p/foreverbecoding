#pragma once
#include<vector>
#include<string>
#include"Pawn.h"

class Player
{
public:
  // Constructor
  Player(int playerId, const std::string& playerColor) : id(playerId), color(playerColor) {}

  // Getters
  int getId() const { return id; }
  std::string getColor() const { return color; }
  const std::vector<Pawn>& getPawns() const { return pawns; }

  // Setters
  void setColor(const std::string& new_color);

  // Pawns
  void createPawns();
  void resetPawns();

  // Helpers
  void coutPawnInfo() const;

private:
  int id;
  std::string color;
  std::vector<Pawn> pawns;
protected:
};

