#include"graphics/graphics_rendering.h"
#include"graphics/graphics_core.h"
#include"graphics/graphics_tileset.h"
#include"graphics/config.h"
#include"game/game_core.h"
#include"game/game_objects.h"
#include"game/game_world.h"
#include"game/game_constants.h"

#include<SDL3/SDL.h>
#include<cassert>

#include<iostream>

#define UNUSED [[maybe_unused]]

namespace Graphics::Rendering {

  SDL_Texture* generateTestBackground( Graphics::Context& g_ctx )
  {
    using namespace Config;
    SDL_Texture* bg = SDL_CreateTexture( g_ctx.renderer,
                                         SDL_PIXELFORMAT_RGBA8888,
                                         SDL_TEXTUREACCESS_TARGET,
                                         WINDOW_WIDTH,
                                         WINDOW_HEIGHT );
    if ( bg == nullptr )
    {
      SDL_Log( "Failed to create texture for background creation! SDL_Error: %s\n", SDL_GetError() );
      assert(false && "oops");
    }

    SDL_SetRenderTarget( g_ctx.renderer, bg ); 
    // cache original color
    Uint8 origR{};
    Uint8 origG{};
    Uint8 origB{};
    SDL_GetTextureColorMod( g_ctx.tilesetTexture24, &origR, &origG, &origB );

    // change color
    SDL_SetTextureColorMod( g_ctx.tilesetTexture24, 255, 100, 0 );

    char symbol = '<';
    auto optPos = Graphics::Tileset::getAsciiSymbolTilesetPosition( symbol );
    assert(optPos.has_value() && "oops"); // TEMP CHECK
    SDL_FRect symbolRect = optPos.value();

    for ( const auto& rect : BACKGROUND_NET )
    {
      SDL_RenderTexture( g_ctx.renderer, g_ctx.tilesetTexture24, &symbolRect, &rect );
    }

    // Restore original color mod
    SDL_SetTextureColorMod( g_ctx.tilesetTexture24, origR, origG, origB );

    // Reset render target back to the window
    SDL_SetRenderTarget( g_ctx.renderer, nullptr );

    return bg;
  }

  ////////////////////////////
  // USE THIS TO MANIPULATE //
  // INDIVIDUAL PIXELS      //
  //////////////////////////// 

  // SDL_Surface* createRegionTilesSurface( [[maybe_un]]Graphics::Context& g_ctx, SandQualia::GameState& state)
  // {
  //   using namespace Config;
  //   SDL_Surface* bg = SDL_CreateSurface( WINDOW_WIDTH, WINDOW_HEIGHT, SDL_PIXELFORMAT_RGBA8888 );
  //   if ( !bg ) 
  //   {
  //     SDL_Log( "Failed to create surface for tiles layer creation! SDL_Error: %s\n", SDL_GetError() );
  //     assert(false && "oops");
  //   }
                        
  //   return bg;
  // }

  SDL_Texture* createRegionTilesTexture( Graphics::Context& g_ctx, SandQualia::GameState& state )
  {
    using namespace Config;
    SDL_Texture* bg = SDL_CreateTexture( g_ctx.renderer,
                                         SDL_PIXELFORMAT_RGBA8888,
                                         SDL_TEXTUREACCESS_TARGET,
                                         WINDOW_WIDTH,
                                         WINDOW_HEIGHT );
    if ( bg == nullptr )
    {
      SDL_Log( "Failed to create texture for background creation! SDL_Error: %s\n", SDL_GetError() );
      assert(false && "oops");
    }

    SDL_SetRenderTarget( g_ctx.renderer, bg ); 
    // cache original color
    Uint8 origR{};
    Uint8 origG{};
    Uint8 origB{};
    SDL_GetTextureColorMod( g_ctx.tilesetTexture24, &origR, &origG, &origB );

    using namespace SandQualia::Objects;
    auto tilesDataArray = getTilesData();
    std::size_t idx{ 0 }; // helping index     \/
    for ( const auto& rect : BACKGROUND_NET )
    {
      const auto tile = state.region.tiles.arr[idx];
      const auto& tileData = tilesDataArray[toIndex(tile)];

      SDL_Color color = tileData.color;
      SDL_SetTextureColorMod( g_ctx.tilesetTexture24, color.r, color.g, color.b );

      auto optPos = Graphics::Tileset::getAsciiSymbolTilesetPosition( tileData.symbol );
      assert(optPos.has_value() && "oops"); // TEMP CHECK
      SDL_FRect symbolRect = optPos.value();

      SDL_RenderTexture( g_ctx.renderer, g_ctx.tilesetTexture24, &symbolRect, &rect );
      ++idx;
    }

    // Restore original color mod
    SDL_SetTextureColorMod( g_ctx.tilesetTexture24, origR, origG, origB );

    // Reset render target back to the window
    SDL_SetRenderTarget( g_ctx.renderer, nullptr );

    return bg;
  }

  void DrawCreaturesLayer( const SandQualia::World::Region::CreatureLayer& creatures )
  {
    using namespace SandQualia::Constants;
    for ( std::size_t j = 0; j < HEIGHT_IN_TILES; ++j )
    {
      for ( std::size_t i = 0; i < WIDTH_IN_TILES; ++i )
      {
        std::size_t one_d_index = (j * WIDTH_IN_TILES + i);
        std::cout << static_cast<int>(creatures.arr[one_d_index]);
      }
      std::cout << '\n';
    }
  }


}