#include"Display.h"
#include"Board.h"
#include"Player.h"
#include"Utils.h"

#include<iostream>
#include<vector>
#include<array>

// ========= LOG =========

void Log::invalidInput() {
  std::cerr << "Invalid input! Please try again." << std::endl;
}

void Log::colorsLeft(const std::vector<id::Color>& availableColors) {
  std::cout << "Available colors: [ ";
  for (size_t i = 0; i < availableColors.size(); ++i) {
    std::cout << Utils::colorToString(availableColors[i]);
    if (i < availableColors.size() - 1) {
      std::cout << ", ";
    }
  }
  std::cout << " ]\n";
}

void Log::playerPicking(int currentPlayer) {
  std::cout << "Player " << currentPlayer << " is picking..." << '\n';
}

void Log::chosenColor(int currentPlayer, const id::Color& pickedColor) {
  std::cout << "[Player " << currentPlayer << " picked " << Utils::colorToString(pickedColor) << "!]\n";
}

void Log::colorAlreadyPicked() {
  std::cerr << "Color already taken!" << std::endl;
}

// ========= Info =========

void Info::PlayerAndPawns(const std::vector<Player>& vecOfPlayers) {
  for (const auto& player : vecOfPlayers) {
    std::cout
      << "Player number " << Utils::numToString(player.getNumber())
      << " / Color " << Utils::colorToString(player.getColor()) << " /"
      << " / has pawn selected " << player.getSelectedPawnId() << " /"
      << " is current " << Utils::boolToString(player.isCurrent()) << '\n';
    for (const auto& pawn : player.getPawnsConst()) {
      std::cout
        << "Pawn ID " << static_cast<int>(pawn.getId())
        << " Color " << Utils::colorToString(pawn.getColor())
        << " Located " << Utils::locationToString(pawn.getLocation())
        << " with track index " << pawn.getTrackIndex() << '\n';
    }
  }
}

void Info::HomeSquareTiles(const std::array<std::array<Tile, 4>, 4>& homeSquares) {
  for (int i = 0; i < 4; ++i) {
    std::cout << "++Base color " << Utils::colorToString(Utils::intToColor(i + 1)) << "++\n";
    for (int j = 0; j < 4; ++j) {
      if (homeSquares[i][j].getPawnsVec().empty()) {
        std::cout << "Tile number " << j << " is Empty.\n";
        continue; 
      }
      Pawn* pawn_ptr = homeSquares[i][j].getPawnsVec().front(); // front cus home tile should never contain more than 1 pawn.
      std::cout
        << "*Tile number " << j << "* (pawn pointers on tile = " << homeSquares[i][j].getPawnsVec().size() << ")";
        Utils::coutPawnInformation(pawn_ptr);
    }
  }
}

void Info::MainTrack(const std::array<Tile, 40>& mainTrack) {
  std::cout << "===========MAIN_TRACK===========\n";
  for (int i = 0; i < 40; ++i) {

    if (mainTrack[i].getPawnsVec().empty()) {
      std::cout << "m_Tile number " << i << " is Empty.\n";
    }
    else if (mainTrack[i].containsOnePawn()) {
      Pawn* pawn_ptr = mainTrack[i].getPawnsVec().front();
      std::cout
        << "*m_Tile number " << i << "* (pawn pointers on tile = " << mainTrack[i].getPawnsVec().size() << ")";
        Utils::coutPawnInformation(pawn_ptr);
    }
    else if (mainTrack[i].containsTwoPawns()) {
      Pawn* pawn_ptr = mainTrack[i].getPawnsVec().front();
      Pawn* second_pawn_ptr = mainTrack[i].getPawnsVec().back();
      std::cout
        << "*m_Tile number " << i << "* (pawn pointers on tile = " << mainTrack[i].getPawnsVec().size() << ") Pawn 1: ";
        Utils::coutPawnInformation(pawn_ptr);
        std::cout << "Pawn 2: ";
        Utils::coutPawnInformation(second_pawn_ptr);
    }
  }
}