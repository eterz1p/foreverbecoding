#pragma once
#include"CircularBuffer.h"
#include"strUtils.h"

#include<vector>
#include<string>
#include<locale>
#include<cassert>

struct Dimesions {
  int width{};
  int height{};
};

class LogBox {
private:
  static constexpr int MIN_SIZE = 2;
  static constexpr int MAX_SIZE = 100;
  static constexpr int MAX_NAME_SIZE = 10;
  static constexpr int FRAME_AND_TITLE_HEIGHT = 2;
public:
  LogBox(int width = 64, int height = 7, char frame = '#', std::string_view name = " LOG ")
    : boxWidth(assertSize(width)),
      boxHeight(assertSize(height)),
      bodyHeight(boxHeight - FRAME_AND_TITLE_HEIGHT),
      frameChar(assertChar(frame)),
      boxName(assertName(name)) {

    constructTitleBar();
    constructEndBar();
  }

  //std::string_view getLogBox();
  //void addLog(const std::string_view message);
  //void refresh();

  bool setWidth(int newWidth) {
    if (newWidth < MIN_SIZE || newWidth > MAX_SIZE) {
      return false;
    }
    boxWidth = newWidth;
    return true;
  }
  bool setHeight(int newHeight) {
    if (newHeight < MIN_SIZE || newHeight > MAX_SIZE) {
      return false;
    }
    boxHeight = newHeight;
    bodyHeight = boxHeight - FRAME_AND_TITLE_HEIGHT;
    return true;
  }

private:
  int boxWidth;
  int boxHeight;
  int bodyHeight;

  char frameChar;
  std::string entryPrefix = "> ";
  std::string boxName;

  std::string titleBar;
  std::vector<std::string> body;
  std::string endBar;

  std::string logBox; // fully constructed LogBox;
  CircularBuffer<std::string, 5> logs;

  void constructTitleBar();
  void constructBody();

  std::string constructLine(const std::string& message);

  const std::string& narrowLine() const;
  std::string msgLine(const std::string& msg) const;
  std::string emptyLine();

  void constructEndBar();

  static int assertSize(int size) {
    assert(size >= MIN_SIZE && "LogBox dimensions must be at least MIN_SIZE");
    assert(size <= MAX_SIZE && "LogBox dimensions cannot excede MAX_SIZE");
    return size;
  }
  static std::string_view assertName(std::string_view name) {
    assert(!name.empty() && "Name cannot be empty!");
    assert(name.size() <= MAX_NAME_SIZE && "Name to long!");
    return name;
  }
  static char assertChar(char c) {
    assert(std::isprint(static_cast<unsigned char>(c)) && "Char must be of printable type!");
    return c;
  }
};