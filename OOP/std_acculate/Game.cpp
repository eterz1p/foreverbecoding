#include"Game.h"
#include"Window.h"

#include<SDL.h>
#include<SDL_image.h>
#include<iostream>

bool Game::initialize()
{
  if (SDL_Init(SDL_INIT_VIDEO) < 0)
  {
    std::cerr 
      << "SDL could not initialize! SDL_Error: " 
      << SDL_GetError() << std::endl;
    return false;
  }

  int imageFlags = IMG_INIT_PNG;

  if (IMG_Init(imageFlags) & imageFlags)
  {
    std::cout << "Hello";
  }

  if (IMG_Init(imageFlags) != imageFlags)
  {
    std::cerr
      << "SDL Image could not initialize! SDL_IMG_Error: "
      << IMG_GetError() << std::endl;
    return false;
  }

  m_window = SDL_CreateWindow(
    Window::Title,
    SDL_WINDOWPOS_CENTERED,
    SDL_WINDOWPOS_CENTERED,
    Window::Width,
    Window::Height,
    SDL_WINDOW_SHOWN);
  if (m_window == nullptr)
  {
    std::cerr 
      << "Window creation failed! SDL_Error: " 
      << SDL_GetError() << std::endl;
    return false;
  }

  m_screenSurface = SDL_GetWindowSurface(m_window);
  if (m_screenSurface == nullptr) 
  {
    std::cerr 
      << "Failed to get window surface! SDL_Error: " 
      << SDL_GetError() << std::endl;
    return false;
  }

  if (SDL_FillRect(m_screenSurface, NULL, SDL_MapRGB(m_screenSurface->format, 0xff, 0x0f, 0xff)) < 0)
  {
    std::cerr
      << "Failed to fill screen surface! SDL_Error: "
      << SDL_GetError() << std::endl;
    return false;
  }

  return true;
}

bool Game::loadAssets()
{  
  m_directionSurfaces[SURFACE_DEFAULT] = loadSurface("data/numbers/zero.png");
  if (m_directionSurfaces[SURFACE_DEFAULT] == nullptr)
  {
    std::cerr
      << "Failed to load asset! SDL_Error: "
      << SDL_GetError() << std::endl;
    return false;
  }

  m_directionSurfaces[SURFACE_UP] = loadSurface("data/numbers/one.png");
  if (m_directionSurfaces[SURFACE_UP] == nullptr)
  {
    std::cerr
      << "Failed to load asset! SDL_Error: "
      << SDL_GetError() << std::endl;
    return false;
  }

  m_directionSurfaces[SURFACE_DOWN] = loadSurface("data/numbers/two.png");
  if (m_directionSurfaces[SURFACE_DOWN] == nullptr)
  {
    std::cerr
      << "Failed to load asset! SDL_Error: "
      << SDL_GetError() << std::endl;
    return false;
  }

  m_directionSurfaces[SURFACE_LEFT] = loadSurface("data/numbers/three.png");
  if (m_directionSurfaces[SURFACE_LEFT] == nullptr)
  {
    std::cerr
      << "Failed to load asset! SDL_Error: "
      << SDL_GetError() << std::endl;
    return false;
  }

  m_directionSurfaces[SURFACE_RIGHT] = loadSurface("data/numbers/four.png");
  if (m_directionSurfaces[SURFACE_RIGHT] == nullptr)
  {
    std::cerr
      << "Failed to load asset! SDL_Error: "
      << SDL_GetError() << std::endl;
    return false;
  }
  return true;
}

void Game::run()
{
  bool quit = false;
  m_currentSurface = m_directionSurfaces[SURFACE_DEFAULT];
  SDL_Event e;

  SDL_Rect rect;

  rect.x = 0;
  rect.y = 0;
  rect.w = Window::Width / 2;
  rect.h = Window::Height / 2;

  float scrollAmout{};

  while (!quit)
  {
    while (SDL_PollEvent(&e) != 0)
    {
      switch (e.type) 
      {
      case SDL_QUIT:
        quit = true;
        break;
      case SDL_KEYDOWN:
        handleKeyPress(e.key.keysym.sym);
        break;
      case SDL_KEYUP:
        m_currentSurface = m_directionSurfaces[SURFACE_DEFAULT];
        break;
      case SDL_MOUSEWHEEL:
        std::cout << "not precise Y: " << e.wheel.y;
      }
    }
    SDL_FillRect(m_screenSurface, NULL, SDL_MapRGB(m_screenSurface->format, 0xff, 0x0f, 0xff));
    SDL_BlitScaled(m_currentSurface, NULL, m_screenSurface, &rect);
    SDL_UpdateWindowSurface(m_window);
  }
}

void Game::close()
{

  if (m_currentSurface)
  {
    m_currentSurface = nullptr;
  }
 
  for (int surf = 0; surf < SURFACE_TOTAL; ++surf)
  {
    if (m_directionSurfaces[surf])
    {
      SDL_FreeSurface(m_directionSurfaces[surf]);
      m_directionSurfaces[surf] = nullptr;
    }
  }

  if (m_window) 
  {
    SDL_DestroyWindow(m_window);
    m_window = nullptr;

    m_screenSurface = nullptr;
  }
  SDL_Quit();
}

SDL_Surface* Game::loadSurface(const char* path)
{
  SDL_Surface* optimizedSurface = nullptr;
  SDL_Surface* loadedSurface = IMG_Load(path);

  if (loadedSurface == nullptr)
  {
    std::cerr
      << "Failed to load image from given path: " << path << std::endl;
    return nullptr;
  }

  optimizedSurface = SDL_ConvertSurfaceFormat(loadedSurface, SDL_PIXELFORMAT_RGBA8888, 0);

  if (optimizedSurface == nullptr)
  {
    std::cerr
      << "Failed conversion to optimized surface for image : " << path << std::endl;
  }
   
  SDL_FreeSurface(loadedSurface);
  return optimizedSurface;
}

void Game::handleKeyPress(SDL_Keycode key)
{
  switch (key)
  {
  case SDLK_w:
    m_currentSurface = m_directionSurfaces[SURFACE_UP];
    break;
  case SDLK_s:
    m_currentSurface = m_directionSurfaces[SURFACE_DOWN];
    break;
  case SDLK_a:
    m_currentSurface = m_directionSurfaces[SURFACE_LEFT];
    break;
  case SDLK_d:
    m_currentSurface = m_directionSurfaces[SURFACE_RIGHT];
    break;
  }
}
