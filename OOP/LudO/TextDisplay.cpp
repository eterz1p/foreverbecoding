#include"TextDisplay.h"
#include"Player.h"
#include"Pawn.h"
#include"Tile.h"
#include"Utils.h"

#include<iostream>
#include<string>
#include<array>
#include<vector>

//#define PAWN_DEBUG
//#define ENTRANCE_DEBUG

void Display::HomeSquares(const std::array<std::array<Tile, 4>, 4>& homeSquares) {
  std::cout << "=========BASES=========\n";
  for (int i = 0; i < 4; ++i) {
    id::Color color = static_cast<id::Color>(i);
    std::cout << "<>Base Color " << Convert::colorToString(color) << "<>\n";
    for (int j = 0; j < 4; ++j) {
      const Tile& tile = homeSquares[i][j];
      Display::SingleTile(tile);
    }
  }
};

void Display::HomeColumns(const std::array<std::array<Tile, 4>, 4>&homeColumns) {
  std::cout << "=========FINISH LINE=========\n";
  for (int i = 0; i < 4; ++i) {
    id::Color color = static_cast<id::Color>(i);
    std::cout << "<>Column Color " << Convert::colorToString(color) << "<>\n";;
    for (int j = 0; j < 4; ++j) {
      const Tile& tile = homeColumns[i][j];
      Display::SingleTile(tile);
    }
  }
  std::cout << "=============================\n";
};

void Display::MainTrack(const std::array<Tile, 40>& MainTrack_) {
  std::cout << "=========MAIN TRACK=========\n";
  for (int i = 0; i < 40; ++i) {
    const Tile& tile = MainTrack_[i];
#ifdef ENTRANCE_DEBUG
    switch (i) {
    case 8: std::cout << "[RED]"; break;
    case 18: std::cout << "[GREEN]"; break;
    case 28: std::cout << "[YELLOW]"; break;
    case 38: std::cout << "[BLUE]"; break;
    default: break;
    }
#endif // ENTRANCE_DEBUG
    Display::SingleTile(tile);
  }
};

void Display::Token(const Pawn* pawn) {
  std::cout
    << "[Pawn " << (static_cast<int>(pawn->getNumber()) + 1)
    << " | Color " << Convert::colorToString(pawn->getColor());
#ifdef PAWN_DEBUG
    std::cout << "(Pawn's current tile: ";
    if (!pawn->getCurrentTile()) {
      std::cout << "Nullptr";
    }
    else {
      std::cout << Convert::locationToString(pawn->getCurrentTile()->getLocationType()) << ' ' << pawn->getCurrentTile()->getIndex() << ')';
    }
#endif // PAWN_DEBUG
    std::cout << "]";
};

void Display::SingleTile(const Tile& tile) {
  std::cout << "Tile " << Convert::locationToString(tile.getLocationType()) << '(' << tile.getIndex() << ") ";
  const auto& pawns = tile.getPawns();
  if (pawns.empty()) {
    std::cout << "[EMPTY]\n";
    return;
  }
  for (const auto& pawn : pawns) {
    Display::Token(pawn);
  }
  std::cout << '\n';
};

void Display::TokenLocation(const Pawn* pawn) {
  std::cout << "[Pawn's current position: ";
  if (!pawn->getCurrentTile()) {
    std::cout << "Nullptr";
  }
  else {
    std::cout << Convert::locationToString(pawn->getCurrentTile()->getLocationType()) << ' ' << pawn->getCurrentTile()->getIndex() << ']';
  }
}

void Display::Message(std::string mess) {
  std::cout << mess;
}

void Display::new_line() {
  std::cout << std::endl;
}


void Display::Title() {
  std::cout
    << "########################\n"
    << "# Welcome to LudoGame! #\n"
    << "########################\n";
}

void Display::Actions() {
  std::cout << "Available commands -> [ ROLL | MOVE | EJECT | SWITCH | PASS ]\n";
}

void Display::AlreadyRolled() {
  std::cout << "You've already rolled! Choose another action.\n";
}

void Display::RollValue(int roll) {
  std::cout << "You've rolled " << roll << "!\n";
}

void Display::PlayerInfo(const Player* player) {
  Display::PlayerLabel(player);
  Display::SelectedPawn(player);
}

void Display::SelectedPawn(const Player* player) {
  std::cout << " Selected Pawn->"; Display::Token(player->getSelectedPawn());
}

void Display::SelectablePawns(const std::vector<Pawn*> playerPawns) {
  std::cout << "[ SELECT A PAWN ]\n";
  std::cout << "Type the number of the pawn (e.g., \"1\" or \"one\").\n";
  std::cout << "Available pawns:\n";
  for (const auto& pawn : playerPawns) {
    if (!pawn->isFinished()) {
      Display::Token(pawn);
      Display::TokenLocation(pawn);
      std::cout << '\n';
    }
  }
}

void Display::PlayerLabel(const Player* player) {
  std::cout
    << "[Player " << Convert::numToString(player->getNumber())
    << " | Color " << Convert::colorToString(player->getColor()) << "]";
}

void Display::PromptColor(int playerNumber) {
  std::cout
    << "Player " << playerNumber << ", please choose your color. (Note: The order in which colors are picked will affect board placement.)\n";
}

void Display::PromptTurn(const Player* player) {
  Display::PlayerLabel(player);
  std::cout << " Turn! Choose your action.\n";
}