#pragma once

struct SDL_Window;
struct SDL_Renderer;
struct SDL_Surface;
struct SDL_Texture;

struct TTF_Font;

namespace SandQualia {
  
  struct Player; 
  struct GameState;

  namespace Menu {
    struct MenuState;
  }

}

namespace Graphics {

  struct Context
  {
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;
    TTF_Font* font = nullptr;

    SDL_Surface* tilesetSurface24 = nullptr;
    SDL_Texture* tilesetTexture24 = nullptr;

    SDL_Texture* background = nullptr;
  };

  bool Init( Context& g_ctx );
  void RenderMenu( Context& g_ctx, const SandQualia::Menu::MenuState& menu );
  void RenderGame( Context& g_ctx, const SandQualia::GameState& state );
  void CleanUp( Context& g_ctx );

  //helpers
  void ConsolePlayerPos( const SandQualia::Player& player );

}

// namespace Colors {
//   constexpr SDL_Color TRANSPARENT { 0x0, 0x0, 0x0, 0x0 };
//   constexpr SDL_Color WHITE { 0xFF, 0xFF, 0xFF, 0xFF };
//   constexpr SDL_Color BLACK { 0x00, 0x00, 0x00, 0xFF };
//   constexpr SDL_Color RED { 0xFF, 0x00, 0x00, 0xFF };
//   constexpr SDL_Color GREEN { 0x00, 0xFF, 0x00, 0xFF };
//   constexpr SDL_Color BLUE { 0x00, 0x00, 0xFF, 0xFF };

//   constexpr std::array<SDL_Color, 5> DESERT_PALETTE {{
//     { 0xF8, 0xE6, 0x72, 0xFF }, // #f8e672
//     { 0xF6, 0xE1, 0x5A, 0xFF }, // #f6e15a
//     { 0xF5, 0xDD, 0x42, 0xFF }, // #f5dd42
//     { 0xF4, 0xD9, 0x2A, 0xFF }, // #f4d92a
//     { 0xF2, 0xD4, 0x12, 0xFF }  // #f2d412
//   }};
// }