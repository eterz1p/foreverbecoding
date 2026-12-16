#pragma once
#include<vector>
#include<array>
#include<unordered_map>
#include<algorithm>
#include"Utils.h"
#include"Player.h"
#include"Pawn.h"
#include<iostream>


class Tile
{
public:

  void addPawn(Pawn* pawn) {
    if (pawn == nullptr) {
      return;
    }
    PawnsOnTile.push_back(pawn);
  }

  void removePawn(Pawn* pawn) {
    if (pawn == nullptr) {
      return;
    }
    std::vector<Pawn*>::iterator it = std::find(PawnsOnTile.begin(), PawnsOnTile.end(), pawn);
    if (it != PawnsOnTile.end()) {
      PawnsOnTile.erase(it);
    }
  }

  bool isEmpty() const {
    return PawnsOnTile.empty();
  }

  const Utils::Colors pawnColorOnTile() const {
    return PawnsOnTile[0]->getColor();
  }

  bool isBlocked() const {
    return PawnsOnTile.size() == 2 && 
      PawnsOnTile[0]->getColor() == PawnsOnTile[1]->getColor();
  }

  Pawn* getPawnOnTile() {  // tutaj brak &
    if (!PawnsOnTile.empty()) {
      return PawnsOnTile[0];
    }
    return nullptr;
  }

  // Helpers

  const std::vector<Pawn*>& getPawnsOnTile() const {
    return PawnsOnTile;
  }

  size_t displayPawnsCount() const {
    return PawnsOnTile.size();
  }

private:
  std::vector<Pawn*> PawnsOnTile;
};



class Board
{
public:

  Board(std::vector<Player>& players) {
    for (auto& player : players) {
      for (auto& pawn : player.getNonConstPawns()) {
        if (pawn.getPosState() != Utils::PositionState::HOME_SQUARE) {
          pawn.setPositionState(Utils::PositionState::HOME_SQUARE);
        }

        Utils::Colors color = pawn.getColor();

        switch (color) {
        case Utils::Colors::BLUE:
          pawn.setPositionIndex(pawn.getId());
          homeSquares[0][pawn.getId()].addPawn(&pawn);
          break;
        case Utils::Colors::RED:
          pawn.setPositionIndex(pawn.getId());
          homeSquares[1][pawn.getId()].addPawn(&pawn);
          break;
        case Utils::Colors::GREEN:
          pawn.setPositionIndex(pawn.getId());
          homeSquares[2][pawn.getId()].addPawn(&pawn);
          break;
        case Utils::Colors::YELLOW:
          pawn.setPositionIndex(pawn.getId());
          homeSquares[3][pawn.getId()].addPawn(&pawn);
          break;
        default:
          break;
        }

      }
    }
  }

  void placePawnOnStartingSquare(Pawn* pawn) {
    if (pawn == nullptr) {  // Not Yet finished
      return;
    }

    Utils::Colors color = pawn->getColor();
    switch (color) {
    case Utils::Colors::BLUE:

      if (mainTrack[0].isBlocked()) {
        return;
      }

      else if (!mainTrack[0].isEmpty() && // if occupied by enemy pawn
        mainTrack[0].pawnColorOnTile() != pawn->getColor()) {
        killPawn(0);
      }

      mainTrack[0].addPawn(pawn);
      break;

    case Utils::Colors::RED:
      mainTrack[10].addPawn(pawn);
      break;
    case Utils::Colors::GREEN:
      mainTrack[20].addPawn(pawn);
      break;
    case Utils::Colors::YELLOW:
      mainTrack[30].addPawn(pawn);
      break;
    default:
      break;
    }
  }

  void killPawn(int mainTrackPos) {
    Pawn* captured = mainTrack[mainTrackPos].getPawnOnTile();
    Utils::Colors captured_color = captured->getColor();
    mainTrack[mainTrackPos].removePawn(captured);
    homeSquares[static_cast<int>(captured_color)][captured->getId()].addPawn(captured);
  }



  void displayMainTrackTiles() const {
    int index{ 0 };
    for (const auto& tile : mainTrack) {
      std::cout << "Tile number " << index << ": " << '\n';
      if (tile.isEmpty()) {
        std::cout << "Empty tile!" << '\n';
      }
      else {
        for (const auto& pawn : tile.getPawnsOnTile()) {
          std::cout << "Color as int: " << static_cast<int>(pawn->getColor()) << '\n';
          std::cout << "Pos state as int: " << static_cast<int>(pawn->getPosState()) << '\n';
          std::cout << "State to main Track State: " << (pawn->getPosState() == Utils::PositionState::MAIN_TRACK) << '\n';
          std::cout << "Pos index: " << pawn->getPosIndex() << '\n';
          std::cout << "Pawn id: " << pawn->getId() << '\n';
        }
      }
      ++index;
    }
  }

  void displayHomeSquares() const {
    int index{ 0 };
    for (int i = 0; i < 4; ++i) {
      if (i == 0) {
        std::cout << "==BLUE BASE!==" << '\n';
      }
      else if (i == 1) {
        index = 0;
        std::cout << "==RED BASE!==" << '\n';
      }
      else if (i == 2) {
        index = 0;
        std::cout << "==GREEN BASE!==" << '\n';
      }
      else {
        index = 0;
        std::cout << "==YELLOW BASE!==" << '\n';
      }
      for (int j = 0; j < 4; ++j) {
        switch (i) {
        case 0: 
        {
          std::cout << "Tile number: " << index++ << '\n';
          if (homeSquares[i][j].isEmpty()) {
            std::cout << "Empty tile!" << '\n';
          }
          else {
            for (const auto& pawn : homeSquares[i][j].getPawnsOnTile()) {
              std::cout << "Pawn Color as int: " << static_cast<int>(pawn->getColor()) << '\n';
              std::cout << "Pawn Pos state as int: " << static_cast<int>(pawn->getPosState()) << '\n';
              std::cout << "Pos index: " << pawn->getPosIndex() << '\n';
              std::cout << "Pawn id: " << pawn->getId() << '\n';
            }
          }
          std::cout << '\n';
          break;
        }
        case 1:
        {
          std::cout << "Tile number: " << index++ << '\n';
          if (homeSquares[i][j].isEmpty()) {
            std::cout << "Empty tile!" << '\n';
          }
          else {
            for (const auto& pawn : homeSquares[i][j].getPawnsOnTile()) {
              std::cout << "Pawn Color as int: " << static_cast<int>(pawn->getColor()) << '\n';
              std::cout << "Pawn Pos state as int: " << static_cast<int>(pawn->getPosState()) << '\n';
              std::cout << "Pos index: " << pawn->getPosIndex() << '\n';
              std::cout << "Pawn id: " << pawn->getId() << '\n';
            }
          }
          std::cout << '\n';
          break;
        }   
        case 2:
        {
          std::cout << "Tile number: " << index++ << '\n';
          if (homeSquares[i][j].isEmpty()) {
            std::cout << "Empty tile!" << '\n';
          }
          else {
            for (const auto& pawn : homeSquares[i][j].getPawnsOnTile()) {
              std::cout << "Pawn Color as int: " << static_cast<int>(pawn->getColor()) << '\n';
              std::cout << "Pawn Pos state as int: " << static_cast<int>(pawn->getPosState()) << '\n';
              std::cout << "Pos index: " << pawn->getPosIndex() << '\n';
              std::cout << "Pawn id: " << pawn->getId() << '\n';
            }
          }
          std::cout << '\n';
          break;
        }
        case 3:
        {
          std::cout << "Tile number: " << index++ << '\n';
          if (homeSquares[i][j].isEmpty()) {
            std::cout << "Empty tile!" << '\n';
          }
          else {
            for (const auto& pawn : homeSquares[i][j].getPawnsOnTile()) {
              std::cout << "Pawn Color as int: " << static_cast<int>(pawn->getColor()) << '\n';
              std::cout << "Pawn Pos state as int: " << static_cast<int>(pawn->getPosState()) << '\n';
              std::cout << "Pos index: " << pawn->getPosIndex() << '\n';
              std::cout << "Pawn id: " << pawn->getId() << '\n';
            }
          }
          std::cout << '\n';
          break;
        }
        default:
          break;
        }
      }
    }
  }





private:

  std::array<Tile, 40> mainTrack;
  std::array<std::array<Tile, 4>, 4> homeColumns;
  std::array<std::array<Tile, 4>, 4> homeSquares;

  void removePawnFromAnyTile(Pawn* pawn) {
    if (pawn == nullptr) {
      return;
    }

    Utils::PositionState state = pawn->getPosState();

    switch (state)
    {
    case Utils::PositionState::HOME_SQUARE: {
      Tile& tile = homeSquares[static_cast<int>(pawn->getColor())][pawn->getPosIndex()];
      tile.removePawn(pawn);
      break;
    }
    case Utils::PositionState::MAIN_TRACK: {
      Tile& tile = mainTrack[pawn->getPosIndex()];
      tile.removePawn(pawn);
      break;
    }
    case Utils::PositionState::HOME_COLUMN: {
      Tile& tile = homeColumns[static_cast<int>(pawn->getColor())][pawn->getPosIndex()];
      tile.removePawn(pawn);
      break;
    }
    default:
      break;
    }

  }

};

