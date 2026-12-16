#pragma once

#include"game/game_core.h"

struct GameState;
union SDL_Event;

namespace SandQualia::Menu {

    struct MenuState
    {
      bool use_default_seed = false; // not anymore
      bool toogle_seed_key_pressed = false;
    };

    enum class Action { NONE = 0, START_GAME_DEFAULT, START_GAME_RANDOM, QUIT };
    Action HandleMenuEvents( MenuState& menu, const SDL_Event& event );
    
}