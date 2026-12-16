#include"Board.h"
#include"TextDisplay.h"
#include"Pawn.h"
#include"enums_id.h"

#include <iostream>

void ejectPawn(Pawn* pawn, Board* board);
void move(Pawn* pawn, int steps, Board* board);

void placePawnInBase(Pawn* pawn, Board* board);

void clearPreviousTile(Pawn* pawn, Board* board);
void transferToNewTile(Pawn* pawn, Tile* newTile, Board* board);

int ssij()
{
  Board* board = new Board();

  Pawn myPawn(id::Number::ONE, id::Color::BLUE);
  Pawn* pawnPtr = &myPawn;

  placePawnInBase(pawnPtr, board);
  ejectPawn(pawnPtr, board);
  ejectPawn(pawnPtr, board);

  Display::HomeSquares(board->getHomeSquares());
  Display::MainTrack(board->getMainTrack());
  Display::HomeColumns(board->getHomeColumns());

  delete board;
  
  return 0;
}

void move(Pawn* pawn, int steps, Board* board) {
  int currentIndex = pawn->getCurrentTileIndex();
  int newTileIndex = (currentIndex + steps) % 40;
  Tile* newTile = board->getMainTileAt(newTileIndex);

  clearPreviousTile(pawn, board);
  transferToNewTile(pawn, newTile, board);

}

void ejectPawn(Pawn* pawn, Board* board) {
  if (!pawn->isBase()) {
    Display::Token(pawn);
    std::cout << " is already out of base!";
    return;
  }
  Tile* startingTile = board->getStartingTile(pawn);

  if (!(startingTile->isEmpty())) {
    /*resolveConflict();*/
  }
  clearPreviousTile(pawn, board);
  transferToNewTile(pawn, startingTile, board);
}

void placePawnInBase(Pawn* pawn, Board* board) {
  Tile* homeTile = board->getHomeTile(pawn);
  clearPreviousTile(pawn, board);
  transferToNewTile(pawn, homeTile, board);
}


void clearPreviousTile(Pawn* pawn, Board* board) {
  if (pawn->getCurrentTile()) {
    Tile* oldTile = pawn->getCurrentTile();
    board->removePawn(pawn, oldTile);
  }
}

void transferToNewTile(Pawn* pawn, Tile* newTile, Board* board) {
  board->placePawn(pawn, newTile);
  pawn->setCurrentTile(newTile);
}


