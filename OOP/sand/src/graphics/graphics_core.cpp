#include"graphics/graphics_core.h"
#include"graphics/config.h"
#include"game/game_core.h"
#include"game/game_constants.h"

#include"graphics/graphics_rendering.h"

#include<SDL3/SDL.h>
#include<cassert>

namespace Graphics {

  void RenderMenu( Context& g_ctx, [[maybe_unused]] const SandQualia::Menu::MenuState& menu )
  {
    SDL_RenderClear( g_ctx.renderer ); //Clear screen [ START OF FRAME ]

    SDL_FRect rct {0, 0, Config::FONT_SIZE * 10, Config::FONT_SIZE * 10};
    SDL_RenderTexture( g_ctx.renderer, g_ctx.tilesetTexture24, nullptr, &rct);

    SDL_RenderPresent( g_ctx.renderer ); //Update screen [ END OF FRAME ]
  }

  void RenderGame( Context& g_ctx, [[maybe_unused]] const SandQualia::GameState& state )
  {
    SDL_RenderClear( g_ctx.renderer ); //Clear screen [ START OF FRAME ]

    SDL_RenderTexture( g_ctx.renderer, g_ctx.background, nullptr, nullptr); // Background Tiles

    Rendering::DrawCreaturesLayer( state.region.creatures );
    ConsolePlayerPos( state.player );

    SDL_RenderPresent( g_ctx.renderer ); //Update screen [ END OF FRAME ]
  }

  void ConsolePlayerPos( const SandQualia::Player& player )
  {
    SDL_Log( "Players pos x: %d | pos y: %d", player.posX, player.posY );
  }

  bool Init( Context& g_ctx )
  {
    if( !SDL_Init( SDL_INIT_VIDEO ) )
    {
      SDL_Log( "SDL could not initialize! SDL_Error: %s\n", SDL_GetError() );
      return false;
    }

    g_ctx.window = SDL_CreateWindow
    ( 
      Config::WINDOW_NAME,
      Config::WINDOW_WIDTH,
      Config::WINDOW_HEIGHT,
      0 // no flags 
    );

    if ( g_ctx.window == nullptr )
    {
      SDL_Log( "Window creation failed! SDL_Error: %s\n", SDL_GetError() );
      return false;
    }

    g_ctx.renderer = SDL_CreateRenderer( g_ctx.window, nullptr );
    if ( g_ctx.renderer == nullptr )
    {
      SDL_Log( "Renderer creation failed! SDL_Error: %s\n", SDL_GetError() );
      return false;
    }
    return true;
  }

  void CleanUp( Context& g_ctx ) 
  { 
    if ( g_ctx.background )
    {
      SDL_DestroyTexture( g_ctx.background );
      g_ctx.background = nullptr;
    }
    if ( g_ctx.tilesetSurface24 )
    {
      SDL_DestroySurface( g_ctx.tilesetSurface24 );
      g_ctx.tilesetSurface24 = nullptr;
    }
    if ( g_ctx.tilesetTexture24 )
    {
      SDL_DestroyTexture( g_ctx.tilesetTexture24 );
      g_ctx.tilesetTexture24 = nullptr;
    }
    if ( g_ctx.renderer )
    {
      SDL_DestroyRenderer( g_ctx.renderer );
      g_ctx.renderer = nullptr;
    }
    if ( g_ctx.window )
    {
      SDL_DestroyWindow( g_ctx.window );
      g_ctx.window = nullptr;
    }
  }

}