#pragma once
#include"Types.h"
#include"Block.h"
#include<array>
#include<unordered_map>

namespace {
  constexpr Byte WIDTH = 32;
  constexpr Byte HEIGHT = 32;
}

class WorldPiece
{
public:
  std::array <Block, (WIDTH* HEIGHT)>& getBlocks() { return blocks; }
  Block& getBlockAt(int x, int y);
private:
  std::array <Block, (WIDTH* HEIGHT)> blocks;
};

