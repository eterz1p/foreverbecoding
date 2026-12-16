#pragma once
#include<array>
namespace LudoBoard {
  class Display {
  private:
    static const std::array<std::array<char, 11>, 11> display_template;
  public:
    void draw();
  };
}
