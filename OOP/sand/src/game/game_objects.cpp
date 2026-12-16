#include"game/game_objects.h"

#include<array>
#include<string>
#include<iostream>

namespace SandQualia::Objects {

  void printTile( const Tile& tile )
  {
    std::cout 
      << "Tile id: " << tile.id << '\n'
      << "Tile name: " << tile.name << '\n'
      << "Tile ascii: " << tile.symbol << '\n'
      << "Tile is walkable: " << tile.walkable << '\n'
      << "Tile color values </> \n"
      << "Red :" << static_cast<int>(tile.color.r) << '\n'
      << "Green :" << static_cast<int>(tile.color.g) << '\n'
      << "Blue :" << static_cast<int>(tile.color.b) << '\n'
      << "Alpha :" << static_cast<int>(tile.color.a) << '\n' <<  std::endl;
  }


  std::array<Tile, toIndex(TileEnum::COUNT)>& getMutableTilesData()
  {
    static std::array<Tile, toIndex(TileEnum::COUNT)> tiles;
    return tiles;
  }

  const std::array<Tile, toIndex(TileEnum::COUNT)>& getTilesData()
  {
    return getMutableTilesData();
  }
  
}

