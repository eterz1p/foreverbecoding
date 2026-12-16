#pragma once
#include"types_id.h"

#include<vector>

class Player;
class Tile;

namespace Log {
  //general log i think
  void invalidInput();

  //color picker
  void colorsLeft(const std::vector<id::Color>& availableColors);
  void playerPicking(int currentPlayer);
  void chosenColor(int currentPlayer, const id::Color& pickedColor);
  void colorAlreadyPicked();
}

namespace Info {
  void PlayerAndPawns(const std::vector<Player>& vecOfPlayers);
  void HomeSquareTiles(const std::array<std::array<Tile, 4>, 4>& homeSquares);
  void MainTrack(const std::array<Tile, 40>& mainTrack);
}