#include"App.h"

namespace Chank {

  App::~App()
  {
    cleanUp();
    
    SDL_Log("Clean up performed by destructor call");
    SDL_Log(mVersion.c_str());
  }

  bool App::init()
  {
    if( !SDL_Init( SDL_INIT_VIDEO ) )
    {
      SDL_Log( "SDL could not initialize! SDL_Error: %s\n", SDL_GetError() );
      return false;
    }

    mAppWindow = SDL_CreateWindow( 
                  mTitle.c_str(),
                  mSettings.screenWidth,
                  mSettings.screenHeight, 0);
    
    if (mAppWindow == nullptr)
    {
      SDL_Log( "Window could not be created! SDL_Error: %s\n", SDL_GetError() );
      SDL_Quit();
		  return false;
    }

    mRenderer = SDL_CreateRenderer(mAppWindow, NULL);
    if (mRenderer == nullptr)
    {
      SDL_Log( "Renderer could not be created! SDL Error: %s\n", SDL_GetError() );
      SDL_Quit();
      return false;
    }

    if ( !SDL_SetRenderDrawColor( mRenderer, 0x0, 0x0, 0x0, 0xFF ) )
    {
      SDL_Log( "Renderer draw color coudl not be set! SDL Error: %s\n", SDL_GetError() );
      SDL_Quit();
      return false;
    }

    return true;
  }

  bool App::loadMedia()
  {
   if ( !mBlockSpriteSheet.loadFromFile(mRenderer, "res/blocks.png") )
   {
    return false;
   }
   return true;
  }

  void App::cleanUp()
  {
    mBlockSpriteSheet.free();

    if (mRenderer)
    {
      SDL_DestroyRenderer(mRenderer);
      mRenderer = nullptr;
    }

    if (mAppWindow)
    {
      SDL_DestroyWindow( mAppWindow );
      mAppWindow = nullptr;
    }

	  SDL_Quit();
  }

  void App::Render()
  {
    static constexpr float blockInPixels = 32;
    SDL_RenderClear(mRenderer);
    int ZLevelToRender = mCamera.getZLevel();
    for (int x = 0; x < ChunkSystem::SIZE_X; ++x)
    {
      for (int y = 0; y < ChunkSystem::SIZE_Y; ++y)
      {
        auto block = mChunkTool.getBlock(x, y, ZLevelToRender);
        BlockProperties blockInfo = BlockInfo::lookup[block.type_id];

        SDL_FRect destRect;

        destRect.x = x * blockInPixels;
        destRect.y = y * blockInPixels;

        destRect.x += mCamera.getCameraX();
        destRect.y += mCamera.getCameraY();
        
        mBlockSpriteSheet.render(destRect.x, destRect.y, &blockInfo.spriteRect);

      }
    }
    SDL_RenderPresent(mRenderer);
  }

  void App::run()
  {
    bool running{true};
    SDL_Event event;

    ChunkSystem::Chunk blankChank = mChunkGen.blank();
    mChunkTool.setChunk(&blankChank);

    while(running)
    {
      while(SDL_PollEvent(&event))
      {
        switch(event.type)
        {
        case SDL_EVENT_QUIT:
          running = false;
          break;
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
          if (event.button.button == SDL_BUTTON_LEFT) 
            {
              mCamera.updateDragStart(event.button);
              mMousePressed = true;    
            }    
          break;
        case SDL_EVENT_MOUSE_BUTTON_UP:
          if (event.button.button == SDL_BUTTON_LEFT) 
            {
              mMousePressed = false;    
            }
          break;   
        default:
          break;
        }
      }
      
      if (mMousePressed)
      {
        mCamera.drag();
      }

      Render();

      SDL_Delay(16);
    }
  }
}
