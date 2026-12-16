#pragma once
#include<SDL.h>
#include"WorldPiece.h"
#include<array>

class Game
{
public:
  Game()
    : m_window{ nullptr },
      m_screenSurface{ nullptr },
      m_currentSurface{ nullptr }
  {
  }
  ~Game() 
  {
    close();
  }

  bool initialize();
  bool loadAssets();
  void run();
  void close();

private:

  enum KeyPress
  {
    SURFACE_DEFAULT,
    SURFACE_UP,
    SURFACE_DOWN,
    SURFACE_LEFT,
    SURFACE_RIGHT,
    SURFACE_TOTAL
  };

  SDL_Window* m_window;
  SDL_Surface* m_screenSurface;

  SDL_Surface* m_currentSurface;
  std::array<SDL_Surface*, SURFACE_TOTAL> m_directionSurfaces{};

  SDL_Surface* loadSurface(const char* path);
  void handleKeyPress(SDL_Keycode key);

};

