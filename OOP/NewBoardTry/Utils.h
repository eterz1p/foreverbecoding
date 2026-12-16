#pragma once

namespace Utils {

  enum class Colors { BLUE, RED, GREEN, YELLOW };

  enum class PositionState {
    HOME_SQUARE,     // Starting area, not on board yet
    START_TILE,  // Entry square for a color
    MAIN_TRACK,    // On the main circular track
    HOME_COLUMN,   // In the final approach to finish
    FINISHED       // Completed the course
  };

  // Position structure to track where a pawn is
  struct Position {
    PositionState state = PositionState::HOME_SQUARE;
    int trackIndex = 0;  // Index on track or in column
  };
}