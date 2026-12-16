#include<iostream>
#include<vector>
#include"Player.h"
#include"Board.h"
#include"Utils.h"
int main() {

  int numOfPlayers{ 3 };
  int currentPlayer{ 0 };
  currentPlayer;

  std::vector<Player> Players;
  for (int i = 0; i < numOfPlayers; ++i) {
    Utils::Colors color = static_cast<Utils::Colors>(i);
    Players.emplace_back(color);
  }

  Board ludo_board(Players);

  //std::cout << Players[0].getPawns()[0].getPosIndex();
  //std::cout << Players[0].getPawns()[1].getPosIndex();
  //std::cout << Players[0].getPawns()[2].getPosIndex();
  //std::cout << Players[0].getPawns()[3].getPosIndex();

  //std::cout << Players[1].getPawns()[0].getPosIndex();
  //std::cout << Players[1].getPawns()[1].getPosIndex();
  //std::cout << Players[1].getPawns()[2].getPosIndex();
  //std::cout << Players[1].getPawns()[3].getPosIndex();
  

  ludo_board.displayHomeSquares();

  
  return 0;
}
