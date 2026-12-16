#include"Utils.h"
#include"enums_id.h"

#include<string>
#include<vector>
#include<chrono>
#include<random>
#include<iostream>
#include<algorithm>

namespace Convert {
  std::string colorToString(id::Color color) {
    switch (color) {
    case id::Color::BLUE: return "BLUE";
    case id::Color::RED: return "RED";
    case id::Color::GREEN: return "GREEN";
    case id::Color::YELLOW: return "YELLOW";
    default: return "Unknown";
    }
  }

  std::string numToString(id::Number num) {
    switch (num) {
    case id::Number::ONE: return "One";
    case id::Number::TWO: return "Two";
    case id::Number::THREE: return "Three";
    case id::Number::FOUR: return "Four";
    default: return "Unknown";
    }
  }

  std::string locationToString(id::Location location) {
    switch (location) {
    case id::Location::HOME_SQUARE: return "HOME SQUARE";
    case id::Location::MAIN_TRACK: return "MAIN TRACK";
    case id::Location::HOME_COLUMN: return "HOME COLUMN";
    case id::Location::DEFAULT_VALUE: return "DEFAULT VALUE";
    default: return "Unknown";
    }
  }
}

namespace Input {
  std::string get() {
    std::string input;
    std::cout << "> ";
    std::getline(std::cin, input);

    //remove whitespaces
    input.erase(remove_if(input.begin(), input.end(), ::isspace), input.end());

    //cast all chars to lower
    for_each(input.begin(), input.end(), [](char& c) { c = static_cast<char>(::tolower(static_cast<unsigned char>(c))); });

    return input;
  }

  int getPlayersCount() {
    std::cout
      << "Enter number of players (2-4) [eg. \"2\" or \"two\"]\n";
    int playerCount{};
    while (true) {
      std::string input = Input::get();
      if (input == "2" || input == "two") {
        playerCount = 2;
      }
      else if (input == "3" || input == "three") {
        playerCount = 3;
      }
      else if (input == "4" || input == "four") {
        playerCount = 4;
      }
      else {
        std::cout << "Invalid input! Please try again.\n";
        continue;
      }
      return playerCount;
    }
  }

  id::Number getNumber() {
    id::Number number;
    while (true) {
      std::string input = Input::get();
      if (input == "1" || input == "one") {
        number = id::Number::ONE;
      }
      else if (input == "2" || input == "two") {
        number = id::Number::TWO;
      }
      else if (input == "3" || input == "three") {
        number = id::Number::THREE;
      }
      else if (input == "4" || input == "four") {
        number = id::Number::FOUR;
      }
      else {
        std::cout << "Invalid input! Please try again.\n";
        continue;
      }
      return number;
    }
  }

  Ludo::Action getAction() {
    std::cout << "Available commands -> [ ROLL | MOVE | EJECT | SWITCH | PASS ]\n";
    Ludo::Action action;
    while (true) {
      std::string input = Input::get();
      if (input == "r" || input == "roll") {
        action = Ludo::Action::ROLL;
      }
      else if (input == "m" || input == "move") {
        action = Ludo::Action::MOVE;
      }
      else if (input == "e" || input == "eject") {
        action = Ludo::Action::EJECT;
      }
      else if (input == "s" || input == "switch") {
        action = Ludo::Action::SWITCH;
      }
      else if (input == "p" || input == "pass") {
        action = Ludo::Action::PASS;
      }
      else {
        std::cout << "Invalid input! Please try again.\n";
        continue;
      }
      return action;
    }
  }

  id::Color getColor(std::vector<id::Color>& availableColors) {

    std::cout << "Available colors -> [ ";
    for (const auto& color : availableColors) {
      std::cout << Convert::colorToString(color) << ' ';
    }
    std::cout << "]\n";

    id::Color pickedColor{};
    while (true) {
      std::string input = Input::get();
      if (input == "b" || input == "blue") {
        pickedColor = id::Color::BLUE;
      }
      else if (input == "r" || input == "red") {
        pickedColor = id::Color::RED;
      }
      else if (input == "g" || input == "green") {
        pickedColor = id::Color::GREEN;
      }
      else if (input == "y" || input == "yellow") {
        pickedColor = id::Color::YELLOW;
      }
      else {
        std::cout << "Invalid input! Please try again.\n";
        continue;
      }

      auto it = std::find(availableColors.begin(), availableColors.end(), pickedColor);
      if (it != availableColors.end()) {
        availableColors.erase(it);
        return pickedColor;
      }
      else {
        std::cout << "Color already picked! Please try again.\n";
      }
    }
  }
}

void Terminal::Clear() {
  std::cout << "\x1B[2J\x1B[1;1H";
}

int Random::NTKR(int n, int k) {
  static uint64_t timeSeed = std::chrono::high_resolution_clock::now().time_since_epoch().count();
  static std::seed_seq ss{ uint32_t(timeSeed & 0xffffffff), uint32_t(timeSeed >> 32) };
  static std::mt19937 mgen(ss);

  // check if user put n <= k to process bounds
  if (n <= k) {
    std::uniform_int_distribution<std::mt19937::result_type> ntkd(n, k);
    return ntkd(mgen);
  }
  else // else n > k, still functions as bounds k to n
  {
    std::uniform_int_distribution<std::mt19937::result_type> ntkd(k, n);
    return ntkd(mgen);
  }
}
