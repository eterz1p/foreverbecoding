#include "utils.h"
namespace Convert {
  std::string colorToStr(Game::Color color) {
    switch (color) {
    case Game::Color::BLUE: return "BLUE";
    case Game::Color::RED: return "RED";
    case Game::Color::GREEN: return "GREEN";
    case Game::Color::YELLOW: return "YELLOW";
    default: return "Unknown";
    }
  }

  std::string numToStr(Game::Number num) {
    switch (num) {
    case Game::Number::ONE: return "ONE";
    case Game::Number::TWO: return "TWO";
    case Game::Number::THREE: return "THREE";
    case Game::Number::FOUR: return "FOUR";
    default: return "Unknown";
    }
  }

  std::string locationToStr(Game::Location location) {
    switch (location) {
    case Game::Location::BASE_SQUARE: return "HOME SQUARE";
    case Game::Location::MAIN_TRACK: return "MAIN TRACK";
    case Game::Location::HOME_COLUMN: return "HOME COLUMN";
    default: return "Unknown";
    }
  }
}