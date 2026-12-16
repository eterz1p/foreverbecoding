#pragma once
#include"types_id.h"

#include<cstdint>

class Pawn {
public:
  Pawn(int8_t id, id::Color color, id::Number number) : Id_(id), Color_(color), Number_(number) {}

  //Getters
  const Brd::Location getLocation() const { return LocationType_; }
  const int8_t getId() const { return Id_; }
  const id::Color getColor() const { return Color_; }
  const id::Number getNumber() const { return Number_; }
  const int getTrackIndex() const { return TrackIndex_; }

  //Setters
  void setLocationType(Brd::Location newLocationType) {
    LocationType_ = newLocationType;
  }

  void setTrackIndex(int newTrackIndex) {
    TrackIndex_ = newTrackIndex;
  }

private:
  Brd::Location LocationType_ = Brd::Location::HOME_SQUARE;
  int8_t Id_;
  id::Color Color_;
  id::Number Number_;
  int TrackIndex_{ -1 };
};