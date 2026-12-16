#include<iostream>
#include<vector>
#include<array>
#include"Player.h"
#include"Board.h"

std::vector<Player> setupPlayers(int playerNumber);
std::vector<const Pawn*> extractPawns(const std::vector<Player>& players);

int main()
{
  const int playerNumber{ 4 };
  std::vector<Player> players{ setupPlayers(playerNumber) };
  std::vector<const Pawn*> pawnsPtr{ extractPawns(players) };
  Board board(extractPawns(players));
  

  for (const auto& pawn : board.PawnsPtr) {
    std::cout << pawn->getOwnerColor() << pawn->getId() << pawn->getOwnerId() << '\n';
  }

  for (auto& player : players) {
    player.setColor("magenta");
  }

  for (const auto& pawn : board.PawnsPtr) {
    std::cout << pawn->getOwnerColor() << pawn->getId() << pawn->getOwnerId() << '\n';
  }

  return 0;
}

std::vector<Player> setupPlayers(int playerNumber) {
  const std::vector<std::string> colors{ "blue", "red", "green", "yellow" };
  std::vector<Player> result;
  if (playerNumber == 2) {
    result.emplace_back(1, colors[0]);
    result.emplace_back(2, colors[2]);
  }
  else {
    for (int i = 1; i <= playerNumber; ++i) {
      result.emplace_back(i, colors[i - 1]);
    }
  }

  for (auto& player : result) {
    player.createPawns();
  }

  return result;
}

std::vector<const Pawn*> extractPawns(const std::vector<Player>& players) {
  std::vector<const Pawn*> result;
  for (const auto& player : players) {
    auto& pawns = player.getPawns();
    for (const Pawn& pawn : pawns) {
      result.push_back(&pawn);
    }
  }
  return result;
}