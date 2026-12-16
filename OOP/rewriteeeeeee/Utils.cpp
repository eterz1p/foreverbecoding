#include"Utils.h"
#include"Pawn.h"

#include<iostream>
#include<algorithm>


std::string Utils::numToString(id::Number num) {
  switch (num) {
  case id::Number::ONE: return "One";
  case id::Number::TWO: return "Two";
  case id::Number::THREE: return "Three";
  case id::Number::FOUR: return "Four";
  default: return "Unknown";
  }
}

std::string Utils::colorToString(id::Color color) {
  switch (color) {
  case id::Color::BLUE: return "Blue";
  case id::Color::RED: return "Red";
  case id::Color::GREEN: return "Green";
  case id::Color::YELLOW: return "Yellow";
  default: return "Unknown";
  }
}

id::Number Utils::intToNumber(int i) {
  switch (i) {
  case 1: return id::Number::ONE;
  case 2: return id::Number::TWO;
  case 3: return id::Number::THREE;
  case 4: return id::Number::FOUR;
  default:
    throw std::invalid_argument("Unexpected value passed to intToNumber");
  }
}

id::Color Utils::intToColor(int i) {
  switch (i) {
  case 1: return id::Color::BLUE;
  case 2: return id::Color::RED;
  case 3: return id::Color::GREEN;
  case 4: return id::Color::YELLOW;
  default:
    throw std::invalid_argument("Unexpected value passed to intToColor");
  }
}

int Utils::colorToInt(id::Color color) {
  switch (color) {
  case id::Color::BLUE: return 0;
  case id::Color::RED: return 1;
  case id::Color::GREEN: return 2;
  case id::Color::YELLOW: return 3;
  default: return -1;
  }
}

std::string Utils::locationToString(Brd::Location location) {
  switch (location) {
  case Brd::Location::HOME_SQUARE: return "Home_Square";
  case Brd::Location::START_TILE: return "Start_Tile";
  case Brd::Location::MAIN_TRACK: return "Main_Track";
  case Brd::Location::HOME_COLUMN: return "Home_Column";
  case Brd::Location::FINISHED: return "Finished";
  default: return "Unknown";
  }
}

std::string Utils::boolToString(bool b) {
  return b ? "true" : "false";
}

void Utils::coutPawnInformation(Pawn*& pawn) {
  std::cout
    << "[Pawn Color " << Utils::colorToString(pawn->getColor())
    << "(with id number " << static_cast<int>(pawn->getId()) 
    << ") | TEAM " << Utils::numToString(pawn->getNumber()) << "]\n";
}


std::string Utils::getProcessedInput() {
  std::string input;
  std::cout << "> ";
  std::getline(std::cin, input);

  //remove whitespaces
  input.erase(remove_if(input.begin(), input.end(), ::isspace), input.end());

  //cast all chars to lower
  for_each(input.begin(), input.end(), [](char& c) { c = static_cast<char>(::tolower(static_cast<unsigned char>(c))); });

  return input;
}