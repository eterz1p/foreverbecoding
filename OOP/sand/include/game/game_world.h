#pragma once
#include"game/game_constants.h"
#include"game/game_objects.h"

#include<array>
#include<cstdint>

namespace SandQualia::World {

    enum class BiomeType { DESERT = 0, ROCKY_DESERT, COUNT };

    struct WorldData
    {
      uint64_t seed{};
    };

    inline void setWorldSeed( WorldData& world, const uint64_t seed )
    {
      world.seed = seed;
    }

  namespace Region {

    struct TileLayer
    {
      std::array<Objects::TileEnum, Constants::TOTAL_TILES_PER_REGION> arr{};
    };

    struct CreatureLayer
    {
      std::array<Objects::CreatureEnum, Constants::TOTAL_TILES_PER_REGION> arr{};
    };

    struct RegionData 
    {
      World::BiomeType biome{ World::BiomeType::DESERT };
      TileLayer tiles;
      CreatureLayer creatures;
    };

    void UpdateCreatureLayer( RegionData& region, const std::vector<Objects::CreatureEnum>& creatures );

  }
  
}