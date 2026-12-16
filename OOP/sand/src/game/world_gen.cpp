#include"game/world_gen.h"
#include"game/game_core.h"
#include"game/game_objects.h"
#include"utils/random.h"
#include"utils/noise_gen.h"

#include<cassert>
#include<algorithm>
#include<cstdint>
#include<iostream> ////////////////////////////////////////////////////////////// DELETe

namespace SandQualia::WorldGen {

  void StartRandomness( uint64_t seed )
  {
    Random::seedRngEngine( seed );
    Noise::seedNoise( Random::getRandInt() );
  }

  void GenerateTiles( GameState& state )
  {
    switch ( state.region.biome )
    {
      case World::BiomeType::DESERT: {
        Noise::freq( 0.08f );
        Noise::noiseType( FastNoiseLite::NoiseType_OpenSimplex2 );
        std::vector<float> noise = Noise::generate2D( Constants::WIDTH_IN_TILES, 
                                                      Constants::HEIGHT_IN_TILES );

          for ( int j = 0; j < Constants::HEIGHT_IN_TILES; ++j )
          {
            for ( int i = 0; i < Constants::WIDTH_IN_TILES; ++i )
            {
              std::size_t idx = static_cast<std::size_t>(j * Constants::WIDTH_IN_TILES + i);
              if ( noise[idx] < 0)
              {
                state.region.tiles.arr[idx] = Objects::TileEnum::RED_SAND;
                std::cout << "*" << ' ';
              } else {
                state.region.tiles.arr[idx] = Objects::TileEnum::SAND;
                std::cout << "~" << ' ';
              }
            }
            std::cout << '\n';
          }
        };

        break;
      default:
        assert(false && "unkown biome type!");
        break;
    }

  }

}