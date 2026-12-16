#pragma once
#include"Board.h"
#include"Player.h"
#include"Pawn.h"
#include"enums_id.h"

#include<memory>

class LudoGame {
public:
  LudoGame()
    : board(std::make_unique<Board>()),
      currentPlayer(0),
      numberOfPlayers(0),
      isGameOver(false) {}
  ~LudoGame() = default;

  void Run();

private:

  static constexpr int MAX_PLAYERS = 4;
  static constexpr int PAWNS_PER_PLAYER = 4;

  //actions
  int roll1d6();
  void endTurn(Player* player);
  void advanceCurrentPlayer();
  void switchSelectedPawn(Player* player);
  bool handleEject(Player* player);

  //

  void InitializeGame();
  void PlayTurn();
  void preparePlayer(int playerNum, id::Color color);
  void createPawns(id::Color color);
  void placePawnInHome(Pawn* pawn);
  void displayBoard();
  void SelectNewPawn(Player* player, Pawn* pawn);
  void updatePawn(Pawn* pawn, Tile* newTile);
  bool resolveConflict(Pawn* pawn, Tile* newTile);


  bool allPawnsHome(Player* player);

  std::vector<Pawn*> getPlayerPawns(Player* player);
  Player* getCurrentPlayer();

  std::unique_ptr<Board> board;
  std::vector<Pawn> pawns;
  std::vector<Player> players;
  int currentPlayer;
  int numberOfPlayers;
  bool isGameOver;
};