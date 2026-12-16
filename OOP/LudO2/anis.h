#pragma once
namespace Ansi {
  inline constexpr const char* CURSOR_SAVE = "\x1b[s";
  inline constexpr const char* CURSOR_RESTORE = "\x1b[u";
  inline constexpr const char* CLEAR_LINE = "\x1b[2K";
  inline constexpr const char* PREVIOUS_LINE = "\x1b[1F";
  inline constexpr const char* CURSOR_HOME = "\x1b[H";
  inline constexpr const char* CSI = "\x1b[";
  inline constexpr const char* CURSOR_HIDE = "\x1b[?25l";
  inline constexpr const char* CURSOR_SHOW = "\x1b[?25h";
}
