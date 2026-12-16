#pragma once
#include"Utils.h"

class Pawn
{
public:

  Pawn(Utils::Colors color, int id) : Color(color), Id(id) {}
  
  int getId() const { return Id; };
  int getPosIndex() const { return pos.trackIndex; }
  const Utils::PositionState getPosState() const { return pos.state; }
  Utils::Colors getColor() const { return Color; }

  void setPositionState(Utils::PositionState new_state) {
    if (new_state == pos.state) {
      return;
    }
    pos.state = new_state;
  };

  void setPositionIndex(int new_index) {
    pos.trackIndex = new_index;
  };
 
private:

  int Id;
  Utils::Position pos;
  Utils::Colors Color;

};

