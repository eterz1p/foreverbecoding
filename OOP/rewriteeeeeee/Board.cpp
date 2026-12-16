#include"Board.h"
#include"Utils.h"
#include"types_id.h"

#include<cassert>
#include<stdexcept>

#include<iostream>

// Places all pawns to thier homes and corresponding home squares (crates pointers to those tiles aswell)
void Board::initialPawnDeployment() { 
  for (Player& player : Players_ref_) {
    for (auto& pawn : player.getPawns()) {

      int homeLocationIndex = static_cast<int>(pawn.getId());
      int teamArrayIndex = static_cast<int>(player.getColor());

      pawn.setLocationType(Brd::Location::HOME_SQUARE);
      pawn.setTrackIndex(homeLocationIndex);
      
      homeSquares_[teamArrayIndex][homeLocationIndex].addPawnPointerToTile(&pawn);
    }
  }
}

Player& Board::getCurrentPlayer()
{
  for (auto& playerRef : Players_ref_) {
    Player& player = playerRef.get();
    if (player.isCurrent()) {
      return player;
    }
  }
  throw std::runtime_error("No current player found");
}

Pawn* Board::getCurrentPlayerSelectedPawn()
{
  Player& currentPlayer = getCurrentPlayer();

  for (auto& pawn : currentPlayer.getPawns()) {
    if (currentPlayer.getSelectedPawnId() == static_cast<int>(pawn.getId())) {
      return &pawn;
    }
  }
  throw std::runtime_error("Current player has no selected pawn");
}

bool Board::isPawnHome(Pawn* pawn)
{
  return pawn->getLocation() == Brd::Location::HOME_SQUARE;
}

bool Board::isPawnFinished(Pawn* pawn)
{
  return pawn->getLocation() == Brd::Location::FINISHED;
}

//===============================================================================================

void Board::pushPawnOutOfBase() {
  Pawn* pawnToBeMoved = getCurrentPlayerSelectedPawn();
  if (!isPawnHome(pawnToBeMoved)) {
    throw std::runtime_error("Pawn already out of base");
    return; // pawn already out of base
  }

  // starting tile is determined based on colors (see startingTiles map)
  int startingTileIdx = startingTiles[pawnToBeMoved->getColor()];

  Tile& startingTile = mainTrack_[startingTileIdx];
  if (startingTile.containsTwoPawns()) {
    throw std::runtime_error("Tile is blocked!, can't exit base!");
    return;
  }
  else if (startingTile.isEmpty()) {
    updateTilesStates(pawnToBeMoved, startingTile);
    updateInternalPawnStates(pawnToBeMoved, Brd::Location::START_TILE, startingTileIdx);
  }
  else if (startingTile.containsOnePawn()) {
    resolveTileConflict(pawnToBeMoved, startingTile, startingTileIdx);
  }
}

void Board::movePawn(int rolled_value) {
  Pawn* pawnToBeMoved = getCurrentPlayerSelectedPawn();

  if (isPawnHome(pawnToBeMoved) || isPawnFinished(pawnToBeMoved)) {
    std::cout << "Selected Pawn is Home or Finished!\n";
    return;
  }
  
  if (pawnToBeMoved->getLocation() == Brd::Location::START_TILE || pawnToBeMoved->getLocation() == Brd::Location::MAIN_TRACK) {
    int current_tile_index = pawnToBeMoved->getTrackIndex();
    int new_tile_index = current_tile_index + rolled_value;

    Tile& tilePawnIsMovingTo = mainTrack_[new_tile_index];

    if (tilePawnIsMovingTo.containsTwoPawns()) {
      std::cout << "Tile is Blocked!";
      return;
    }

    else if (tilePawnIsMovingTo.isEmpty()) {
      updateTilesStates(pawnToBeMoved, tilePawnIsMovingTo);
      updateInternalPawnStates(pawnToBeMoved, Brd::Location::MAIN_TRACK, new_tile_index);
    }

    else if (tilePawnIsMovingTo.containsOnePawn()) {
      Pawn* occupying_pawn = tilePawnIsMovingTo.returnPtrToPawn();
      if (pawnToBeMoved->getColor() == occupying_pawn->getColor()) {
        updateTilesStates(pawnToBeMoved, tilePawnIsMovingTo);
        updateInternalPawnStates(pawnToBeMoved, Brd::Location::MAIN_TRACK, new_tile_index);
      }
      else {
        moveToBase(occupying_pawn);
        updateTilesStates(pawnToBeMoved, tilePawnIsMovingTo);
        updateInternalPawnStates(pawnToBeMoved, Brd::Location::MAIN_TRACK, new_tile_index);
      }
    }
  }
}

//===============================================================================================

void Board::updateInternalPawnStates(Pawn* pawn, Brd::Location new_location, int newTrackIndex) {
  pawn->setLocationType(new_location);
  pawn->setTrackIndex(newTrackIndex);
}

void Board::updateTilesStates(Pawn* pawn, Tile& new_tile) {
  Tile& old_tile = getCurrentTileOfPawn(pawn);
  old_tile.removePawnPointerFromTile(pawn);
  new_tile.addPawnPointerToTile(pawn);
}

void Board::resolveTileConflict(Pawn* pawn, Tile& tile, int tileIndex) {

  id::Color outing_color = pawn->getColor();
  Pawn* occupying_pawn = tile.returnPtrToPawn();

  if (outing_color == occupying_pawn->getColor()) {
    updateTilesStates(pawn, tile);
    updateInternalPawnStates(pawn, Brd::Location::START_TILE, tileIndex);
  }
  else if (outing_color != occupying_pawn->getColor()) {
    moveToBase(occupying_pawn);

    updateTilesStates(pawn, tile);
    updateInternalPawnStates(pawn, Brd::Location::START_TILE, tileIndex);
  }
}

void Board::moveToBase(Pawn* pawn) {
  Tile& base_tile = getCorrespondingBaseTile(pawn);
  int baseTrackIndex = static_cast<int>(pawn->getId());

  updateTilesStates(pawn, base_tile);
  updateInternalPawnStates(pawn, Brd::Location::HOME_SQUARE, baseTrackIndex);
}


Tile& Board::getCurrentTileOfPawn(Pawn* pawn)
{
  Brd::Location location = pawn->getLocation();
  id::Color team_color = pawn->getColor();
  int trackIndex = pawn->getTrackIndex();

  switch (location) {
  case Brd::Location::HOME_SQUARE:
  {
    Tile& tile = homeSquares_[Utils::colorToInt(team_color)][trackIndex];
    return tile;
  }
  case Brd::Location::MAIN_TRACK:
  case Brd::Location::START_TILE:
  {
    Tile& tile = mainTrack_[trackIndex];
    return tile;
  }
  case Brd::Location::HOME_COLUMN:
  {
    Tile& tile = homeColumns_[Utils::colorToInt(team_color)][trackIndex];
    return tile;
  }
  default:
    throw std::runtime_error("Invalid pawn location in getCurrentTileOfPawn");
  }
}

Tile& Board::getCorrespondingBaseTile(Pawn* pawn) {
  id::Color team_color = pawn->getColor();
  int baseTrackIndex = static_cast<int>(pawn->getId());
  Tile& tile = homeSquares_[Utils::colorToInt(team_color)][baseTrackIndex];
  return tile;
}