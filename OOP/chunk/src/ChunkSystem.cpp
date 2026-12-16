#include"ChunkSystem.h"

#include<cassert>

namespace ChunkSystem {
  
  /* 
  * SLICE SECTION
  */

  Slice::Slice(Fill fillType)
  {
    init();
    fill(fillType); 
  }

  Block& Slice::getBlock(int x, int y)
  {
    assert((x >= 0 && x < SIZE_X) && "Wrong x value!");
    assert((y >= 0 && y < SIZE_Y) && "Wrong y value!");

    int index = y * SIZE_X + x;
    return m_container[index];
  }

  void Slice::init() 
  {
    m_container.reserve(SIZE_X * SIZE_Y);
  }

  void Slice::fill(Fill fillType) 
  {
    Block block;
    switch (fillType) 
    {
    case Fill::Air:   block.type_id = BlockInfo::BlockID::Air; break;
    case Fill::Stone: block.type_id = BlockInfo::BlockID::Stone; break;
    case Fill::Dirt:  block.type_id = BlockInfo::BlockID::Dirt; break;
    case Fill::Grass: block.type_id = BlockInfo::BlockID::Grass; break;
    default:
      assert(false && "Unhandled Slice fill type enum value!");
      break;
    }
    m_container.assign(SIZE_X * SIZE_Y, block);
  }

  /* 
  * CHUNK SECTION
  */

  Chunk::Chunk() 
  { 
    m_shelf.reserve(SIZE_Z); 
  }

  Slice& Chunk::getSlice(int z_level)
  {
    assert((z_level >= 0 && z_level < SIZE_Z) && "Wrong z value!");
    return m_shelf[z_level];
  }

  std::vector<Slice>& Chunk::getShelf()
  {
    return m_shelf;
  }

  /* 
  * GENERATOR SECTION
  */

  Chunk ChunkGenerator::blank()
  {
    Chunk newChunk;
    for (int slice = 0; slice < SIZE_Z; ++slice)
    {
      Slice airSlice{Slice::Fill::Grass};
      newChunk.getShelf().push_back(airSlice);
    }
    return newChunk;
  }

  Chunk ChunkGenerator::flat()
  { 
    Chunk newChunk;
    return newChunk; // TODO
  }

  /* 
  * CHUNKTOOL SECTION
  */

  Slice& ChunkTool::getSlice(int z_level)
  {
    assert(m_chunkInMemory);
    return m_chunkInMemory->getSlice(z_level);
  }

  Block& ChunkTool::getBlock(int x, int y, int z_level)
  {
    assert(m_chunkInMemory && "Chunk not in memory!");
    Slice& slice = getSlice(z_level);          
    Block& block = slice.getBlock(x, y);        
    return block;
  }

};