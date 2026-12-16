#pragma once
#include"Block.h"
#include"BlockInfo.h"

#include<vector>

namespace ChunkSystem {

  static constexpr int SIZE_X = 16;
  static constexpr int SIZE_Y = 16;
  static constexpr int SIZE_Z = 64;
  
  /* 
  * SLICE SECTION
  */

  struct Slice
  {
    enum class Fill { Air = 0, Stone, Dirt, Grass };
  public:
    Slice(Fill fillType);

    Block& getBlock(int x, int y);

  private:
    std::vector<Block> m_container;
    void init();
    void fill(Fill fillType);
  }; 

  /* 
  * CHUNK SECTION
  */

  struct Chunk
  {
  public:
    Chunk();
    Slice& getSlice(int z_level);
    std::vector<Slice>& getShelf();
  private:
    std::vector<Slice> m_shelf;
  };

  /* 
  * GENERATOR SECTION
  */

  class ChunkGenerator
  {
  public:
    Chunk blank();
    Chunk flat();
  private:     
  };

  /* 
  * CHUNKTOOL SECTION
  */

  class ChunkTool
  {
  public:
    ChunkTool() : m_chunkInMemory(nullptr) { }
    ChunkTool(Chunk* chunk) : m_chunkInMemory(chunk) { }

    Slice& getSlice(int z_level);
    Block& getBlock(int x, int y, int z_level);
    
    bool chunkInMemory() const {return (m_chunkInMemory != nullptr); }

    void setChunk(Chunk* chunk) { m_chunkInMemory = chunk; }
    Chunk* getChunk() const { return m_chunkInMemory; }

  private:
    Chunk* m_chunkInMemory;
  };


};
