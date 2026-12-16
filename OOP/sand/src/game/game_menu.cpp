#include"game/game_menu.h"
#include<SDL3/SDL.h>

namespace SandQualia::Menu {

  Action HandleMenuEvents( MenuState& menu, const SDL_Event& event )
  {
    if ( event.type == SDL_EVENT_KEY_DOWN )
    {
      switch ( event.key.key )
      {
        case SDLK_SPACE:
          if ( menu.use_default_seed ) { return Action::START_GAME_DEFAULT; }
          return Action::START_GAME_RANDOM;
        case SDLK_R:
          menu.use_default_seed = !menu.use_default_seed;
          menu.toogle_seed_key_pressed = true;

          #ifdef DEBUG
            SDL_Log("Use default seed: %s", menu.use_default_seed ? "true" : "false");
          #endif

          return Action::NONE;
        default:

          #ifdef DEBUG
            SDL_Log("Default key press test!");
          #endif
          return Action::NONE;
      }
    } 
    else if ( event.type == SDL_EVENT_KEY_UP )
    {
      switch ( event.key.key )
      {
        case SDLK_R:
          menu.toogle_seed_key_pressed = false;
          return Action::NONE;
        case SDLK_ESCAPE:
          return Action::QUIT;
        default:
        
          #ifdef DEBUG
            SDL_Log("Default key up test!");
          #endif

          return Action::NONE;
      }
    }
    return Action::NONE;
  }

}
