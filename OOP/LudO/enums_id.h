#pragma once
namespace id {
  enum class Color { BLUE, RED, GREEN, YELLOW };
  enum class Number { ONE, TWO, THREE, FOUR };
  enum class Location {
    DEFAULT_VALUE,
    HOME_SQUARE,     // Starting area, not on board yet
    MAIN_TRACK,    // On the main circular track
    HOME_COLUMN,   // In the final approach to finish
  };
}
namespace Ludo {
  enum class Action {
    ROLL,
    MOVE,
    EJECT,
    SWITCH,
    PASS
  };
}