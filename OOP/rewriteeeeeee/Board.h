#pragma once
#include"Player.h"
#include"Pawn.h"
#include"types_id.h"

#include<vector>
#include<array>
#include<algorithm>
#include<functional>

class Tile {
public:

  void addPawnPointerToTile(Pawn* pawn) {
    PawnsOnTile_.push_back(pawn);
  }

  void removePawnPointerFromTile(Pawn* pawn) {
    std::vector<Pawn*>::iterator it = std::find(PawnsOnTile_.begin(), PawnsOnTile_.end(), pawn);
    if (it != PawnsOnTile_.end()) {
      PawnsOnTile_.erase(it);
    }
  }
 
  //Getters
  bool isEmpty() { return PawnsOnTile_.empty(); }
  bool containsOnePawn() const { return PawnsOnTile_.size() == 1; }
  bool containsTwoPawns() const { return PawnsOnTile_.size() == 2; }
  const std::vector<Pawn*>& getPawnsVec() const { return PawnsOnTile_; }
  Pawn*& getFirstPawnOnTile() { return PawnsOnTile_.front(); } // not used anywhere
  Pawn* returnPtrToPawn() { return PawnsOnTile_.front(); } // only works if theres one pawn

private:
  std::vector<Pawn*> PawnsOnTile_;
};

class Board {
public:

  Board(const std::vector<std::reference_wrapper<Player>>& refs) : Players_ref_(refs) {
  initialPawnDeployment();
  }

  // array getters (probably only for dev display use)
  const std::array<std::array<Tile, 4>, 4>& getHomeSquares() const { return homeSquares_; }
  const std::array<std::array<Tile, 4>, 4>& getHomeColumns() const { return homeColumns_; }
  const std::array<Tile, 40>& getMainTrack() const { return mainTrack_; }

  //movesss
  void pushPawnOutOfBase();
  void movePawn(int rolled_value);

private:
  
  // for constructor
  void initialPawnDeployment();

  //moving logic
  Tile& getCurrentTileOfPawn(Pawn* pawn);
  void updateInternalPawnStates(Pawn* pawn, Brd::Location new_location, int newTrackIndex);
  void updateTilesStates(Pawn* pawn, Tile& tilePawnIsMovingTo);
  void resolveTileConflict(Pawn* pawn, Tile& tile, int tileIndex);
  void moveToBase(Pawn* pawn);

  //helpers
  Player& getCurrentPlayer();
  Pawn* getCurrentPlayerSelectedPawn();
  bool isPawnHome(Pawn* pawn);
  bool isPawnFinished(Pawn* pawn);
  Tile& getCorrespondingBaseTile(Pawn* pawn);

  // ======================================================
  std::vector<std::reference_wrapper<Player>> Players_ref_;

  // Board representation as arrays
  std::array<std::array<Tile, 4>, 4> homeSquares_;
  std::array<std::array<Tile, 4>, 4> homeColumns_;
  std::array<Tile, 40> mainTrack_;

  // Safe starting tiles
  std::unordered_map<id::Color, int> startingTiles{
    {id::Color::BLUE, 0},
    {id::Color::RED, 10},
    {id::Color::GREEN, 20},
    {id::Color::YELLOW, 30}
  };
};