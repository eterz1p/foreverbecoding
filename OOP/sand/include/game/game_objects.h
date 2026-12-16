#pragma once
#include<SDL3/SDL_pixels.h>
#include<array>
#include<vector>
#include<string>
#include<cstdint>
#include<cassert>

namespace SandQualia::Objects {

    enum class TileEnum : uint8_t
    {
      EMPTY = 0,
      SAND,
      RED_SAND,
      COUNT
    };

    enum class CreatureEnum : uint8_t
    {
      EMPTY = 0,
      PLAYER,
      DOG,
    };

    struct Tile {
      SDL_Color color;
      std::string name;
      int id;
      char symbol;
      bool walkable;
    };

    template <typename E>
    constexpr std::size_t toIndex(E e)
    {
      assert(static_cast<int>(e) >= 0 && "Enum value must be positive!");
      return static_cast<std::size_t>(e);
    }

    void printTile( const Tile& tile ); // helperrr

    std::array<Tile, toIndex(TileEnum::COUNT)>& getMutableTilesData();
    const std::array<Tile, toIndex(TileEnum::COUNT)>& getTilesData();
    
}
