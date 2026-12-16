#include "WorldPiece.h"

Block& WorldPiece::getBlockAt(int x, int y)
{
  int index = y * WIDTH + x; // row-major order
  return blocks[index];
}
