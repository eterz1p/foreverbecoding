#include"graphics/graphics_font.h"
#include"graphics/graphics_core.h"
#include"graphics/config.h"

#include<SDL3_ttf/SDL_ttf.h>
#include<string>

namespace Graphics::Font {

  bool InitFont()
  {
    if ( !TTF_Init() )
    {
      SDL_Log( "SDL_ttf could not initialize! SDL_Error: %s\n", SDL_GetError() );
      return false;
    }
    return true;
  }

  bool LoadFont( Graphics::Context& g_ctx, const std::string& path_to_ttf )
  {
    g_ctx.font = TTF_OpenFont( path_to_ttf.c_str(), Config::FONT_SIZE );
    if ( g_ctx.font == nullptr )
    {
      SDL_Log( "Loading font failed! SDL_Error: %s\n", SDL_GetError() );
      return false;
    }
    return true;
  }

  void CleanUp( Graphics::Context& g_ctx )
  {
    if ( g_ctx.font )
    {
      TTF_CloseFont( g_ctx.font );
      g_ctx.font = nullptr;
    }
    TTF_Quit();
  }
  
}