#pragma once
#include"types_id.h"

#include<string>
class Pawn;

namespace Utils {
  //converts
  std::string numToString(id::Number num);
  std::string colorToString(id::Color color);
  std::string locationToString(Brd::Location location);
  id::Number intToNumber(int i);
  id::Color intToColor(int i);
  int colorToInt(id::Color color);
  std::string boolToString(bool b);

  //input
  std::string getProcessedInput();

  //display helper
  void coutPawnInformation(Pawn*& pawn);
}