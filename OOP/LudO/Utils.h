#pragma once
#include"enums_id.h"

#include<vector>
#include<string>

namespace Convert {
  std::string colorToString(id::Color color);
  std::string locationToString(id::Location location);
  std::string numToString(id::Number num);
}

namespace Input {
  std::string get();
  int getPlayersCount();
  id::Color getColor(std::vector<id::Color>& availableColors);
  Ludo::Action getAction();
  id::Number getNumber();
}

namespace Random {
  int NTKR(int n, int k);
}

namespace Terminal {
  void Clear();
}