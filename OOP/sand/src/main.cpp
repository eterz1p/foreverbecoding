#include"game/game_core.h"
#include"game/game_data_loader.h"
#include"graphics/graphics.h"

#include<SDL3/SDL_main.h>

namespace {
  // helper functions
  bool InitializeGraphics( Graphics::Context& g_ctx ) 
  {
    return Graphics::Init( g_ctx ) &&
           Graphics::Font::InitFont() &&
           Graphics::Font::LoadFont( g_ctx, "res/square.ttf" ) &&
           Graphics::Tileset::createTilesets( g_ctx );
  }

  void CleanUpGraphics( Graphics::Context& g_ctx ) 
  {
    Graphics::Font::CleanUp( g_ctx );
    Graphics::CleanUp( g_ctx );
    SDL_Quit();
  }
}

int main( [[maybe_unused]] int argc, [[maybe_unused]] char* args[] )
{
  Graphics::Context g_ctx;
  if ( !InitializeGraphics( g_ctx ) )
  {
    CleanUpGraphics( g_ctx );
    return EXIT_FAILURE;
  }

  if ( !SandQualia::DataLoader::loadTilesData( "data/tiles.json" ) )
  {
    CleanUpGraphics( g_ctx );
    return EXIT_FAILURE;
  }

  SandQualia::Play( g_ctx );

  CleanUpGraphics( g_ctx );

  return EXIT_SUCCESS; 
}

