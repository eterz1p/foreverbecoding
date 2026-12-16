#pragma once
#include<array>
#include<string>
#include<vector>

class Tile;
class Pawn;
class Player;

namespace Display {
  void HomeSquares(const std::array<std::array<Tile, 4>, 4>& homeSquares);
  void HomeColumns(const std::array<std::array<Tile, 4>, 4>& homeColumns);
  void MainTrack(const std::array<Tile, 40>& MainTrack_);
  void SingleTile(const Tile& tile);
  void Token(const Pawn* pawn);
  void TokenLocation(const Pawn* pawn);

  void Message(std::string mess);
  void new_line();


  void Title();
  void Actions();
  void AlreadyRolled();
  void RollValue(int roll);
  void PlayerInfo(const Player* player);
  void PlayerLabel(const Player* player);
  void SelectedPawn(const Player* player);
  void SelectablePawns(const std::vector<Pawn*> playerPawns);
  void PromptColor(int playerNumber);
  void PromptTurn(const Player* player);
}