#pragma once
#include"graphics/graphics_core.h"
#include"graphics/config.h"

#include<SDL3/SDL_rect.h>
#include<SDL3/SDL_surface.h>

#include<array>
#include<optional>

namespace Graphics::Tileset {
  
  constexpr std::array<SDL_FRect, 100> TILESHEET_NET = []() 
  {
    std::array<SDL_FRect, 100> positions{};
    float font_size = static_cast<float>(Config::FONT_SIZE);
    std::size_t index{ 0 };
    for ( int y = 0; y < 10; ++y ) // << inverted here ???
    {
      for ( int x = 0; x < 10; ++x )
      { 
      float posX = static_cast<float>(x);
      float posY = static_cast<float>(y);
      positions[index] = { posX * font_size,
                           posY * font_size,
                           font_size,
                           font_size };
      ++index;
      } 
    }
    return positions;
  }();

  bool createTilesets( Graphics::Context& g_ctx );
  SDL_Surface* makeTilesetSurface( Graphics::Context& g_ctx );
  std::optional<SDL_FRect> getAsciiSymbolTilesetPosition( char symbol );


}