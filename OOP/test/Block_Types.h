#pragma once
#include"Custom_Types.h"
#include<unordered_map>
#include<string>

namespace Blocks {
  enum class BlockID : Byte
  {
    AIR = 0,
    GRASS,
    STONE
  };

  struct BlockInfo
  {
    std::string name{};
    std::string texture{};
    bool isSolid;
  };

  const std::unordered_map<BlockID, BlockInfo>& getBlockLookup()
  {
    static const std::unordered_map<BlockID, BlockInfo> blockLookup
    {
      {BlockID::AIR, {"Air", "None", false}},
      {BlockID::GRASS, {"Grass", "grass.png", true}},
      {BlockID::STONE, {"Stone", "stone.png", true}},
    };

    return blockLookup;
  }
}

