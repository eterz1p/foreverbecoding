#include"Custom_Types.h"
#include"Block_Types.h"

#include<iostream>
#include<unordered_map>
#include<array>

namespace {
  constexpr Byte WIDTH = 32;
  constexpr Byte HEIGHT = 32;
}

struct Block
{
  Byte type_id{ 0 };
};

class WorldPiece
{
public:
  std::array <Block, ( WIDTH * HEIGHT )>& getBlocks() { return blocks; }
  Block& getBlockAt(int x, int y)
  {
    int index = y * WIDTH + x; // row-major order
    return blocks[index];
  }
private:
  std::array <Block, ( WIDTH * HEIGHT )> blocks;
};

void renderPiece(WorldPiece* piece)
{
  for (int x = 0; x < WIDTH; ++x)
  {
    for (int y = 0; y < HEIGHT; ++y)
    {
      std::cout << static_cast<int>(piece->getBlockAt(x, y).type_id);
    }
    std::cout << '\n';
  }
}

int main(int argc, char* args[]) 
{
  argc, args;
  WorldPiece piece;
  renderPiece(&piece);

  return 0;
}