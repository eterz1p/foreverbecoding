#pragma once
#include<cstdint>

namespace SandQualia::Entities {
  using EntityID = uint32_t;

  struct NewPlayerIdea 
  {
    EntityID id{ 0 };
    Position pos;
    char symbol = 64; /* @ */
  };

  struct Position
  {
    int x{};
    int y{};
  };


}
