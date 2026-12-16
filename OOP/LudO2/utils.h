#pragma once
#include"enums.h"
#include<string>
namespace Convert {
  std::string numToStr(Game::Number num);
  std::string colorToStr(Game::Color color);
  std::string locationToStr(Game::Location location);
}
