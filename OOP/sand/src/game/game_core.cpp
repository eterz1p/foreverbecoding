#include"game/game_core.h"
#include"game/game_menu.h"
#include"game/game_objects.h"
#include"game/world_gen.h"
#include"game/game_constants.h"
#include"graphics/graphics.h"
#include"utils/random.h"

#include<SDL3/SDL.h>

#include<cassert>
#include<cstdint>
#include<thread> 
#include<chrono>

#include<iostream>

namespace SandQualia {

  void HandleGameEvents( PlayerAction& p_action, const SDL_Event& event )
  {
    if ( event.type == SDL_EVENT_KEY_DOWN )
    {
      if ( p_action.type == PlayerAction::Movement::DONE && p_action.keyReleased )
      {
        switch ( event.key.key )
        {
          case SDLK_KP_8: p_action.type = PlayerAction::Movement::UP; break;
          case SDLK_KP_2: p_action.type = PlayerAction::Movement::DOWN; break;
          case SDLK_KP_4: p_action.type = PlayerAction::Movement::LEFT; break;
          case SDLK_KP_6: p_action.type = PlayerAction::Movement::RIGHT; break;
          case SDLK_KP_7: p_action.type = PlayerAction::Movement::UP_L; break;
          case SDLK_KP_9: p_action.type = PlayerAction::Movement::UP_R; break;
          case SDLK_KP_1: p_action.type = PlayerAction::Movement::DOWN_L; break;
          case SDLK_KP_3: p_action.type = PlayerAction::Movement::DOWN_R; break;
          default: break;
        }
        p_action.lastPressedMovementKey = event.key.key;
        p_action.keyReleased = false;
      }
    }
    else if ( event.type == SDL_EVENT_KEY_UP )
    {
      if ( event.key.key == p_action.lastPressedMovementKey )
      {
        p_action.keyReleased = true;
      }
    }
  }


  void UpdatePlayer( Player& player, PlayerAction& p_action )
  {
    switch( p_action.type )
    {
      case PlayerAction::Movement::UP: MovePlayer( player, 0, -1 ); break;
      case PlayerAction::Movement::DOWN: MovePlayer( player, 0, 1 ); break;
      case PlayerAction::Movement::LEFT: MovePlayer( player, -1, 0 ); break;
      case PlayerAction::Movement::RIGHT: MovePlayer( player, 1, 0 ); break;
      case PlayerAction::Movement::UP_L: MovePlayer( player, -1, -1 ); break;
      case PlayerAction::Movement::UP_R: MovePlayer( player, 1, -1 ); break;
      case PlayerAction::Movement::DOWN_L: MovePlayer( player, -1, 1 ); break;
      case PlayerAction::Movement::DOWN_R: MovePlayer( player, 1, 1 ); break;
      case PlayerAction::Movement::DONE: break;
      default:
        SDL_Log("Unknown player action! Action type: %d", static_cast<int>(p_action.type));
        assert(false && "oops");
      break;    
    }
    p_action.type = PlayerAction::Movement::DONE;
  }

  bool inRegionBoundries( int regionPosX, int regionPosY ) 
  {
    return regionPosX >= 0 && regionPosX < Constants::WIDTH_IN_TILES 
        && regionPosY >= 0 && regionPosY < Constants::HEIGHT_IN_TILES;
  }

  void MovePlayer( Player& player, int dx, int dy )
  {
    if (inRegionBoundries( player.posX + dx, player.posY + dy ))
    {
      player.posX += dx;
      player.posY += dy;
    }
  }


  void Play( Graphics::Context& g_ctx )
  {
    SandQualia::GameState state;
    SandQualia::Menu::MenuState menu;

    SDL_Event event;

    auto msPerFrame = std::chrono::duration<double, std::milli>( 1000.0 / Config::TARGET_FPS );
    auto lastTime = std::chrono::steady_clock::now();
    while ( state.running )
    {
      while ( SDL_PollEvent( &event ) != 0 )
      {
        if ( event.type == SDL_EVENT_QUIT ) { state.running = false; }
        switch ( state.gamePhase )
        {
          case GamePhase::MENU:
          {
            Menu::Action action = Menu::HandleMenuEvents( menu, event );
            switch( action )
            {
              case Menu::Action::START_GAME_RANDOM:
                SDL_Log("RANDOM START"); // for me //
                SandQualia::World::setWorldSeed( state.world, Random::generateRandomSeed() );
                WorldGen::StartRandomness( state.world.seed );
                WorldGen::GenerateTiles( state );
                g_ctx.background = Graphics::Rendering::createRegionTilesTexture( g_ctx, state );
                state.gamePhase = GamePhase::PLAYING;
              break;
              case Menu::Action::START_GAME_DEFAULT:
                SDL_Log("DEFAULT START"); // for me // 
                SandQualia::World::setWorldSeed( state.world, 61616060 );
                WorldGen::StartRandomness( state.world.seed );
                WorldGen::GenerateTiles( state );
                g_ctx.background = Graphics::Rendering::createRegionTilesTexture( g_ctx, state );
                state.gamePhase = GamePhase::PLAYING;
              break;
              case Menu::Action::QUIT:
                SandQualia::Quit( state );
              break;
              case Menu::Action::NONE: // do nothing
              break;
              default:
                SDL_Log("Unknown menu action! Menu action type:  %d", static_cast<int>(action));
                assert(false && "oops");
                SandQualia::Quit( state );
              break;
            }
            break;
          }
          case GamePhase::PLAYING:
            HandleGameEvents( state.p_action, event );
            break;
          default:
            SDL_Log("Unknown game phase! Game phase type: %d", static_cast<int>(state.gamePhase));
            assert(false && "oops");
            SandQualia::Quit( state );
          break;
        }
      }

      switch ( state.gamePhase )
      {
        case GamePhase::MENU:
          break;
        case GamePhase::PLAYING:
          UpdatePlayer( state.player, state.p_action );  
          break;
        default:
          SDL_Log("Unknown game phase! Game phase type: %d", static_cast<int>(state.gamePhase));
          assert(false && "oops");
          SandQualia::Quit( state );
        break;
      }

      if ( std::chrono::steady_clock::now() > ( lastTime + msPerFrame ) )
      {
        switch ( state.gamePhase )
        {
          case GamePhase::MENU:
            Graphics::RenderMenu( g_ctx, menu );
          break;
          case GamePhase::PLAYING:
            Graphics::RenderGame( g_ctx, state );
          break;
          default:
            SDL_Log("Unknown game phase! Game phase type: %d", static_cast<int>(state.gamePhase));
            assert(false && "oops");
            SandQualia::Quit( state );
          break;
        }
        lastTime += std::chrono::duration_cast<std::chrono::steady_clock::duration>(msPerFrame);
      } else {
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
      }
    }
  }


  void Quit( GameState& state )
  {
    state.running = false;
  }

}
