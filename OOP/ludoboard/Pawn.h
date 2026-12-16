#pragma once
#include <string>

class Player;

class Pawn
{
public:
  enum class PawnState { HOME, ACTIVE, BASE, FINISHED };

  //Constructor
  Pawn(int pawnId, Player* pawnOwner) : id(pawnId), owner(pawnOwner) {}

  //Getters
  std::string getOwnerColor() const;
  int getOwnerId() const;

  PawnState getState() const { return state; }
  int getId() const { return id; }

  //Setters
  void setState(PawnState newState);

  // Main
  void reset();

  //Helpers
  void coutInfo() const;

private:
  PawnState state{ PawnState::HOME };
  Player* owner;
  int id;

protected:
};

