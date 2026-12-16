#include"LudoGame.h"
#include"TextDisplay.h"
#include"Utils.h"

#include<string>
#include<vector>
#include <iostream>

void LudoGame::Run() {

  Display::Title();
  InitializeGame();

  while (!isGameOver) {
    displayBoard();
    PlayTurn();
    //CheckForWin();
  }
}

void LudoGame::PlayTurn() {
  Player* player = getCurrentPlayer();
  Display::PromptTurn(player);

  int rollResult{};
  bool rollDone{ false };

  bool turnOver{ false };
  while (!turnOver) {
    Ludo::Action action = Input::getAction();

    switch (action) {
    case Ludo::Action::ROLL:
      if (rollDone) {
        Display::AlreadyRolled();
        break;
      }
      rollResult = roll1d6();
      Display::RollValue(rollResult);
      rollDone = true;
      break;
    case Ludo::Action::MOVE:
      break;
    case Ludo::Action::EJECT:
      if (!rollDone) {
        Display::Message("You havent yet rolled your dice! Type \"roll\" to do so.\n");
        break;
      }
      if (rollResult != 6) {
        Display::Message("To eject pawn you need to roll 6!\n");
        break;
      }
      bool success = handleEject(player);
      if (success) {
        turnOver = true;
      }
      break;
    case Ludo::Action::SWITCH:
      switchSelectedPawn(player);
      break;
    case Ludo::Action::PASS:
      endTurn(player);
      turnOver = true;
      break;
    }
  }
}



void LudoGame::InitializeGame() {
  numberOfPlayers = 0; // maybe at this to some kind of cleanup function
  players.reserve(MAX_PLAYERS);
  pawns.reserve(MAX_PLAYERS * PAWNS_PER_PLAYER);

  std::vector<id::Color> availableColors
  {
  id::Color::BLUE,
  id::Color::RED,
  id::Color::GREEN,
  id::Color::YELLOW
  };


  numberOfPlayers = Input::getPlayersCount();

  for (int playerNum = 1; playerNum <= numberOfPlayers; ++playerNum) {
    Display::PromptColor(playerNum);
    id::Color color{ Input::getColor(availableColors) };
    preparePlayer(playerNum, color);
  }
  // sets all pawns to thier corresponding home tiles
  for (auto& pawn : pawns) {
    placePawnInHome(&pawn);
  }

  Terminal::Clear();

  for (const auto& player : players) {
    Display::PlayerInfo(&player);
    std::cout << '\n';
  }
}

bool LudoGame::allPawnsHome(Player* player) {
  for (const auto& pawn : getPlayerPawns(player)) {
    if (!pawn->isBase()) {
      return false;
    }
  }
  return true;
}

void LudoGame::preparePlayer(int playerNum, id::Color color) {
  createPawns(color);
  players.emplace_back(static_cast<id::Number>(playerNum - 1), color);
  Pawn* first_pawn = getPlayerPawns(&players.back()).front();
  players.back().selectPawn(first_pawn);
}

void LudoGame::createPawns(id::Color color) {
  for (int currentNumber = 0; currentNumber < PAWNS_PER_PLAYER; ++currentNumber) {
    id::Number number = static_cast<id::Number>(currentNumber);
    pawns.emplace_back(number, color);
  }
}

void LudoGame::placePawnInHome(Pawn* pawn) {
  if (!pawn->getCurrentTile()) {
    Tile* homeTile = board->getHomeTile(pawn);
    pawn->setCurrentTile(homeTile);
    board->placePawn(pawn, homeTile);
  }
  //finish him;
}

void LudoGame::displayBoard() {
  Display::HomeSquares(board->getHomeSquares());
  Display::MainTrack(board->getMainTrack());
  Display::HomeColumns(board->getHomeColumns());
}

Player* LudoGame::getCurrentPlayer() {
  return &players[currentPlayer];
}

std::vector<Pawn*> LudoGame::getPlayerPawns(Player* player) {
  std::vector<Pawn*> playerPawns;
  for (auto& pawn : pawns) {
    if (pawn.getColor() == player->getColor()) {
      playerPawns.push_back(&pawn);
    }
  }
  return playerPawns;
}

int LudoGame::roll1d6() {
  return Random::NTKR(1, 6);
}

bool LudoGame::resolveConflict(Pawn* pawn, Tile* newTile) {
  if (newTile->containsTwoPawns()) {
    Display::Message("Tile is blocked");
    return false;
  }
  std::vector<Pawn*> pawnsOnTile = newTile->getPawns();
  Pawn* occupyingPawn = pawnsOnTile[0];

  if (pawn->getColor() == occupyingPawn->getColor()) {
    updatePawn(pawn, newTile);
    return true;
  }
  //capturePawn(occupyingPawn);
  updatePawn(pawn, newTile);
  return true;
}


bool LudoGame::handleEject(Player* player) {
  Pawn* selectedPawn = player->getSelectedPawn();
  if (!selectedPawn->isBase()) {
    Display::Message("This pawn is not in base!");
    return false;
  }
  Tile* startingTile = board->getStartingTile(selectedPawn);

  if (startingTile->isEmpty()) {
    updatePawn(selectedPawn, startingTile);
    return true;
  }

  return resolveConflict(selectedPawn, startingTile);
}


void LudoGame::endTurn(Player* player) {
  auto playerNumber = Convert::numToString(player->getNumber());
  Display::Message("[Player "); Display::Message(playerNumber); std::cout << "]\n";
  advanceCurrentPlayer();
}

void LudoGame::advanceCurrentPlayer() {
  currentPlayer = (currentPlayer + 1) % numberOfPlayers;
}



void LudoGame::SelectNewPawn(Player* player, Pawn* pawn) {
  player->selectPawn(pawn);
  Display::Message("You've selected -> "); // new line false!
  Display::Token(pawn);
  Display::TokenLocation(pawn);
  std::cout << '\n';
}

void LudoGame::updatePawn(Pawn* pawn, Tile* newTile) {
  Tile* oldTile = pawn->getCurrentTile();
  board->removePawn(pawn, oldTile);
  board->placePawn(pawn, newTile);
  pawn->setCurrentTile(newTile);
}


void LudoGame::switchSelectedPawn(Player* player) {
  std::vector<Pawn*> playerPawns = getPlayerPawns(player);
  Display::SelectablePawns(playerPawns);
  id::Number newPawnNumber = Input::getNumber();

  int pawnIdx = static_cast<int>(newPawnNumber);
  Pawn* pawn = playerPawns[pawnIdx];

  if (pawn->getNumber() == player->getSelectedPawn()->getNumber()) {
    Display::Message("This pawn is already selected!");
    return;
  }

  if (pawn->isFinished()) {
    Display::Message("This pawn is already finished, choose diffrent one!");
    return;
  }

  SelectNewPawn(player, pawn);
}