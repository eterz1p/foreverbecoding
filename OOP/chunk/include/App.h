#pragma once

#include<SDL3/SDL.h>

#include"ChunkSystem.h"
#include"Camera.h"
#include"Texture.h"
#include"BlockInfo.h"
#include"version.h"

#include<string>

namespace Chank {

  struct Settings
  {
    int screenWidth = 1280;
    int screenHeight = 720;
    int targetFPS = 60;
  };


  class App
  {
  public:
    ~App();
    bool init();
    bool loadMedia();
    void run();
  private:
    ChunkSystem::ChunkGenerator mChunkGen;
    ChunkSystem::ChunkTool mChunkTool;
    Camera mCamera;
    Settings mSettings;
    LTexture mBlockSpriteSheet;

    const std::string mTitle = "Chank";
    const std::string mVersion = Chank_VERSION_STRING;

    SDL_Window* mAppWindow = nullptr;
    SDL_Renderer* mRenderer = nullptr;

    bool mMousePressed = false;

    void Render();
    void cleanUp();
  };
}
