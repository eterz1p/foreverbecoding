#include"game/game_data_loader.h"
#include"game/game_objects.h"
#include"json.hpp"

#include<fstream>
#include<string>
#include<cassert>

namespace SandQualia::DataLoader {

  bool loadTilesData( const std::string& path_to_tiles )
  {
    std::ifstream rawTileData( path_to_tiles );
    if ( !rawTileData )
    {
      assert(false && "Failed at ifstream tiles data loader");
      return false;
    }

    nlohmann::json jsonData;
    try
    {
      jsonData = nlohmann::json::parse( rawTileData );
    } 
    catch (nlohmann::json::parse_error& ex)
    {
      return false;
    }

    auto& tilesDataArray = SandQualia::Objects::getMutableTilesData();
    for ( const auto& tileData : jsonData )
    {
      SandQualia::Objects::Tile tile;

      //if json data missing
      if ( !tileData.contains("id") ||
           !tileData.contains("name") || 
           !tileData.contains("ascii") || 
           !tileData.contains("walkable") ||
           !tileData.contains("color") )
      {
        return false;
      }

      tile.id = tileData["id"].get<int>();
      tile.name = tileData["name"].get<std::string>();
      tile.symbol = tileData["ascii"].get<char>();
      tile.walkable = tileData["walkable"].get<bool>();

      std::vector<int> colorVec = tileData["color"].get<std::vector<int>>();
      if ( colorVec.size() != 4 ) { return false; }

      tile.color = {
          static_cast<Uint8>(colorVec[0]),
          static_cast<Uint8>(colorVec[1]),
          static_cast<Uint8>(colorVec[2]),
          static_cast<Uint8>(colorVec[3])
      };

      tilesDataArray[static_cast<std::size_t>(tile.id)] = tile;

    }
    return true;
  }

}