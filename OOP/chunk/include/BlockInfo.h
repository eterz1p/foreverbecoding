#pragma once
#include<SDL3/SDL.h>
#include"Types.h"

#include<array>

struct BlockProperties
{
  const char* name{};
  bool isTransparent{};
  SDL_FRect spriteRect{};
};

namespace BlockInfo 
{
  enum BlockID : Byte
  {
    Air,
    Stone,
    Dirt,
    Grass,
    TotalBlocks
  };

  inline static const std::array<BlockProperties, TotalBlocks> lookup = {
      BlockProperties {"Air", true, {0, 0, 32, 32}},
      BlockProperties {"Stone", false, {96, 0, 32, 32}},
      BlockProperties {"Dirt", false, {64, 0, 32, 32}},
      BlockProperties {"Grass", false, {32, 0, 32, 32}}
  };
};




