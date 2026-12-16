#pragma once

namespace Config {

  inline constexpr const char* WINDOW_NAME = "Sand Qualia";
  inline int WINDOW_WIDTH = 1280;
  inline int WINDOW_HEIGHT = 720;
  inline double TARGET_FPS = 60.0;
  inline constexpr int FONT_SIZE = 24; // 24px.
  inline constexpr int ASCII_PRINTABLE_MIN = 32;
  inline constexpr int ASCII_PRINTABLE_MAX = 126;
  
}

//80 X 45 -> 16px [ 3600 CELLS ]
//53,333333 X 30 -> 24px [ 1590 CELLS ]