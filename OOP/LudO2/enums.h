#pragma once
namespace Game {
  enum class Color { BLUE, RED, GREEN, YELLOW };
  enum class Number { ONE, TWO, THREE, FOUR };
  enum class Location {
    BASE_SQUARE,     // Starting area
    MAIN_TRACK,      // On the main circular track
    HOME_COLUMN,     // In the final approach to finish
  };
}