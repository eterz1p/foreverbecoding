#include"Display.h"
#include"Cursor.h"
#include"Board.h"
#include"Player.h"
#include"Tile.h"
#include"Pawn.h"
#include"utils.h"

#include<iostream>

namespace GameObject {
  std::string drawPawn(const Pawn* pawn) {
    if (!pawn) {
      return "[ NOT SELECTED ]";
    }
    return "[" + Convert::colorToStr(pawn->getColor()) + " PAWN | NUMBER " + Convert::numToStr(pawn->getNumber()) + "]";
  }
  std::string drawPlayer(const Player& player) {
    return "[ PLAYER " + Convert::numToStr(player.getNumber()) + " | " + "COLOR " + Convert::colorToStr(player.getColor()) + " ]";
  }
}

void Display::render(const Board& board, const Player& player) {
  text_board.drawBoard(board);
  hud.drawHud(player);
}

void Display::sendLog(std::string_view msg) {
  msg;
}


void BoardTextDisplay::drawBoard(const Board& board) {
  drawBases(board.getBases());
  drawTrack(board.getMainTrack());
  drawColumns(board.getColumns());
}
void BoardTextDisplay::drawBases(const std::array<std::array<Tile, 4>, 4>& bases) {
  std::cout << "=========BASES=========\n";
  for (int team = 0; team < 4; ++team) {
    Game::Color color = static_cast<Game::Color>(team);
    std::cout << "<>Base Color " << Convert::colorToStr(color) << "<>\n";
    for (int position = 0; position < 4; ++position) {
      drawTile(bases[team][position]);
    }
  }
};
void BoardTextDisplay::drawColumns(const std::array<std::array<Tile, 4>, 4>& columns) {
  std::cout << "=========FINISH LINE=========\n";
  for (int team = 0; team < 4; ++team) {
    Game::Color color = static_cast<Game::Color>(team);
    std::cout << "<>Column Color " << Convert::colorToStr(color) << "<>\n";
    for (int position = 0; position < 4; ++position) {
      drawTile(columns[team][position]);
    }
  }
};
void BoardTextDisplay::drawTrack(const std::array<Tile, 40>& track) {
  std::cout << "=========MAIN TRACK=========\n";
  for (int index = 0; index < 40; ++index) {
    drawTile(track[index]);
  }
}
void BoardTextDisplay::drawTile(const Tile& tile) {
  std::cout << "Tile " << Convert::locationToStr(tile.getLocation()) << '(' << tile.getIndex() << ") ";
  if (tile.getState() == Tile::State::EMPTY) {
    std::cout << "[EMPTY]\n";
    return;
  }
  const std::vector<Pawn*>& pawns = tile.getPawns();
  for (const Pawn* pawn : pawns) {
    GameObject::drawPawn(pawn);
  }
  std::cout << '\n';
}

void HudInfo::drawHud(const Player& player) {
  std::cout
    << "Active player: " << GameObject::drawPlayer(player) << '\n'
    << "Selected pawn: " << GameObject::drawPawn(player.getSelectedPawn()) << '\n'
    << "Available commands -> [ ROLL | MOVE | EJECT | SWITCH | PASS ]";
}

void Log::out(std::string_view msg) {
  std::cout << "[LOG]: " << msg;
}

