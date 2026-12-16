#include"graphics/graphics_tileset.h"
#include"graphics/graphics_core.h"
#include"graphics/config.h"

#include<SDL3/SDL.h>
#include<SDL3_ttf/SDL_ttf.h>
#include<cassert>

namespace Graphics::Tileset {

  bool createTilesets( Context& g_ctx )
  {
    g_ctx.tilesetSurface24 = makeTilesetSurface( g_ctx );
    if ( g_ctx.tilesetSurface24 == nullptr )
    {
      SDL_Log("Tileset surface creation Failed!");
      assert(false && "oops");
      return false;
    }
    g_ctx.tilesetTexture24 = SDL_CreateTextureFromSurface( g_ctx.renderer, g_ctx.tilesetSurface24 );
    if ( g_ctx.tilesetTexture24 == nullptr )
    {
      SDL_Log("Tileset texture creation Failed!");
      assert(false && "oops");
      return false;
    }
    return true;
  }

  SDL_Surface* makeTilesetSurface( Graphics::Context& g_ctx )
  {
    using namespace Config;
    constexpr int SURFACE_DIMENSION = FONT_SIZE * 10; // we make 10 by 10 sheet

    if ( g_ctx.font == nullptr )
    { 
      SDL_Log( "Font not loaded!" );
      assert( false && "oops" );
    }
    
    SDL_Surface* result = nullptr;
    result = SDL_CreateSurface( SURFACE_DIMENSION,
                                SURFACE_DIMENSION,
                                SDL_PIXELFORMAT_RGBA8888 );
    if ( result == nullptr )
    {
      SDL_Log( "Failed to create surface for font sheet! SDL_Error: %s\n", SDL_GetError() );
      assert(false && "oops");
    }

    SDL_Surface* glyph = nullptr;
    std::size_t index{ 0 };
    // loop over printable ascii symbols
    for ( int asciiSymbol = ASCII_PRINTABLE_MIN; asciiSymbol <= ASCII_PRINTABLE_MAX; ++asciiSymbol )
    {
      if ( asciiSymbol == ASCII_PRINTABLE_MIN ) // create surface manually for space for it
      {                                         // to not be transparent
        glyph = SDL_CreateSurface( FONT_SIZE,
                                   FONT_SIZE,
                                   SDL_PIXELFORMAT_RGBA8888 );
        if ( glyph != nullptr )
        {
          Uint32 white = SDL_MapSurfaceRGBA(glyph, 255, 255, 255, 255);
          SDL_FillSurfaceRect( glyph, nullptr, white );
        }
      } else { // non space symbols
        glyph = TTF_RenderGlyph_Shaded( g_ctx.font,
                                        static_cast<Uint32>(asciiSymbol),
                                        { 0xFF, 0xFF, 0xFF, 0xFF }, //fg
                                        { 0x0, 0x0, 0x0, 0x0 } ); //bg  
      }
      
      if ( glyph == nullptr )
      {
        SDL_Log( "Glyph creation failed for ASCII %d ('%c')! SDL_Error: %s\n", 
                  asciiSymbol, asciiSymbol, SDL_GetError() );
        SDL_DestroySurface( result );
        result = nullptr;
        assert(false && "oops");
      }

      // cast FRect to Rect, maybe utils laters
      SDL_FRect fRect = TILESHEET_NET[index];
      int x = static_cast<int>(fRect.x);
      int y = static_cast<int>(fRect.y);
      int w = static_cast<int>(fRect.w);
      int h = static_cast<int>(fRect.h);
      SDL_Rect iRect = { x, y, w, h };

      SDL_BlitSurface( glyph, nullptr, result, &iRect);

      SDL_DestroySurface( glyph );
      glyph = nullptr; // Good practice to avoid dangling pointers
    
      ++index;  
    }
    return result;
  }

  std::optional<SDL_FRect> getAsciiSymbolTilesetPosition( char symbol )
  {
    using namespace Config;
    int asciiSymbol = static_cast<int>(symbol);
    if ( asciiSymbol >= ASCII_PRINTABLE_MIN && asciiSymbol <= ASCII_PRINTABLE_MAX )
    {
      std::size_t index = static_cast<std::size_t>( asciiSymbol - ASCII_PRINTABLE_MIN );
      return TILESHEET_NET[index];
    }
    return std::nullopt;
  }

}