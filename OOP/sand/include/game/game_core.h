#pragma once

#include"game/game_world.h"

#include<cstdint>

//////////////////////////
// Forward declarations //
//////////////////////////
union SDL_Event;
namespace Graphics {
  struct Context;
}

struct MenuState;

namespace SandQualia {

  enum class GamePhase { MENU = 0, PLAYING };

  struct Player 
  {
    int posX{ 25 };
    int posY{ 15 };
    char symbol = 64; /* @ */

    // void Spawn( int x, int y )
    // {
      
    // }
  };

  struct PlayerAction
  {
    enum class Movement { 
                          DONE = 0,
                          LEFT,
                          RIGHT,
                          UP,
                          DOWN,
                          UP_L,
                          UP_R,
                          DOWN_L,
                          DOWN_R,
                        };
    
    bool keyReleased = true;
    Uint32 lastPressedMovementKey{};
    Movement type = Movement::DONE;
  };

  struct GameState
  {
    World::WorldData world;
    World::Region::RegionData region;
    Player player;
    PlayerAction p_action;
    GamePhase gamePhase{ GamePhase::MENU };
    bool running = true;
  };

  void Play( Graphics::Context& ctx );
  void Quit( GameState& state );
  void HandleGameEvents( PlayerAction& p_action, const SDL_Event& event );
  void UpdatePlayer( Player& player, PlayerAction& p_action );
  void MovePlayer( Player& player, int dx, int dy );
  bool inRegionBoundries( int posX, int posY );

}







 