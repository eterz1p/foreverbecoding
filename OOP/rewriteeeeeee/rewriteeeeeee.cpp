#include"Player.h"
#include"Utils.h"
#include"Display.h"
#include"Board.h"
#include"types_id.h"

#include<iostream>
#include<algorithm>
#include<vector>

std::vector<id::Color> getColors(int playerCount);
void setCurrentPlayer(std::vector<Player>& Players, int new_current);

// GAME MENAGER SOMETIME LATER
int main()
{
  // GET NUMBER OF PLAYERS TODO
  int numberOfPlayers{ 1 };
  int currentPlayer{ 1 };
  // GET PLAYER COLORS
  std::vector<id::Color> colors = getColors(numberOfPlayers);

  // CREATE A VECTOR OF PLAYERS (All objects should refer to this when necessary.)
  std::vector<Player> Players;
  for (int i = 1; i <= colors.size(); ++i) {
    Players.emplace_back(Utils::intToNumber(i), colors[i - 1]);
  }

  // SET CURRENT PLAYER
  setCurrentPlayer(Players, currentPlayer);

  // CREATE A VECTOR OF REFERENCES TO PLAYER ONLY FOR BOARD!!!!!
  std::vector<std::reference_wrapper<Player>> playerRefs;
  for (Player& player : Players) {
    playerRefs.push_back(std::ref(player));
  }

  Board board(playerRefs); // Board gets players

  board.pushPawnOutOfBase();

  // Display info about players and thier pawns
  Info::PlayerAndPawns(Players);
  Info::HomeSquareTiles(board.getHomeSquares());
  Info::MainTrack(board.getMainTrack());

  return 0;
}

std::vector<id::Color> getColors(int playerCount) {

  std::vector<id::Color> availableColors{
    id::Color::BLUE,
    id::Color::RED,
    id::Color::GREEN,
    id::Color::YELLOW
  };

  std::vector<id::Color> pickedColors;
  int playerPicking{ 1 };

  while (pickedColors.size() < playerCount) {

    if (availableColors.size() == 1) {
      id::Color onlyColorLeft = availableColors.front();
      pickedColors.push_back(onlyColorLeft);
      Log::chosenColor(playerPicking, onlyColorLeft);
      break;
    }

    // Display availabe colors and prompt user for input
    Log::colorsLeft(availableColors);
    Log::playerPicking(playerPicking);
    std::string input = Utils::getProcessedInput();

    id::Color chosenColor{};
    if (input == "b" || input == "blue") {
      chosenColor = id::Color::BLUE;
    }
    else if (input == "r" || input == "red") {
      chosenColor = id::Color::RED;
    }
    else if (input == "g" || input == "green") {
      chosenColor = id::Color::GREEN;
    }
    else if (input == "y" || input == "yellow") {
      chosenColor = id::Color::YELLOW;
    }
    else {
      Log::invalidInput();
      continue;
    }

    auto it = std::find(availableColors.begin(), availableColors.end(), chosenColor);
    if (it != availableColors.end()) {
      pickedColors.push_back(chosenColor);
      Log::chosenColor(playerPicking, chosenColor);
      availableColors.erase(it);
      playerPicking++;
    }
    else {
      Log::colorAlreadyPicked();
    }
  }
  return pickedColors;
}

void setCurrentPlayer(std::vector<Player>& Players, int new_current) {
  if (new_current < 1 || new_current > Players.size()) {
    std::cout << "Player number out of range!\n";
    return;
  }
  if (Players[new_current - 1].isCurrent()) {
    std::cout << "Player already current!\n";
    return;
  }

  for (auto& player : Players) { // clear of bool
    player.setAsWaiting();
  }
  Players[new_current - 1].setAsCurrent();
}