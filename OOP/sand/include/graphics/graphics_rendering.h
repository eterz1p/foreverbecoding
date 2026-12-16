#pragma once
#include"game/game_constants.h"
#include"graphics/config.h"

#include<array>
#include<SDL3/SDL_rect.h>

namespace SandQualia {
  struct GameState;
}

namespace SandQualia::World::Region {
  struct CreatureLayer;
}

namespace Graphics {
  struct Context;
}

struct SDL_Texture;
struct SDL_Surface;

namespace Graphics::Rendering {

  constexpr std::array<SDL_FRect, SandQualia::Constants::TOTAL_TILES_PER_REGION> BACKGROUND_NET = []()
  {
    std::array<SDL_FRect, SandQualia::Constants::TOTAL_TILES_PER_REGION> background_net{};
    float font_size = static_cast<float>(Config::FONT_SIZE);
    std::size_t index{ 0 };
    for ( int y = 0; y < SandQualia::Constants::HEIGHT_IN_TILES; ++y )
    {
      for ( int x = 0; x < SandQualia::Constants::WIDTH_IN_TILES; ++x )
      {
        float posX = static_cast<float>(x);
        float posY = static_cast<float>(y);
        background_net[index] = { posX * font_size,
                                  posY * font_size,
                                  font_size,
                                  font_size };
        ++index;
      }
    }
    return background_net;
  }();

  [[maybe_unused]] SDL_Texture* generateTestBackground( Graphics::Context& g_ctx );
  SDL_Texture* createRegionTilesTexture( Graphics::Context& g_ctx, SandQualia::GameState& state );
  void DrawCreaturesLayer( const SandQualia::World::Region::CreatureLayer& layer );

  //SDL_Surface* createRegionTilesSurface( Graphics::Context& g_ctx, SandQualia::GameState& state);
  //void ApplyBoxBlur( SDL_Surface* surf );

}