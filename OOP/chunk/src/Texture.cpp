#include"Texture.h"

LTexture::LTexture() 
{
  mTexture = nullptr;
  mRenderer = nullptr;
  mHeight = 0;
  mWidth = 0;
}

LTexture::~LTexture()
{
  free();
}

bool LTexture::loadFromFile(SDL_Renderer* renderer, std::string path)
{
  free();

  if (renderer == nullptr)
  {
    SDL_Log("Passed renderer pointer can't be null to load texture");
    return false;
  }

  mRenderer = renderer;

  mTexture = IMG_LoadTexture(renderer, path.c_str());
  if (mTexture == nullptr)
  {
    SDL_Log( "Unable to create texture from %s! SDL Error: %s\n", path.c_str(), SDL_GetError() );
    free(); // free any progress made
    return false;
  }
  if (!SDL_GetTextureSize(mTexture, &mWidth, &mHeight))
  {
    SDL_Log( "Unable to get texture size from %s! SDL Error: %s\n", path.c_str(), SDL_GetError() );
    free();
    return false;
  }
  return true;
}

void LTexture::render(float x, float y, SDL_FRect* clip)
{
  assert(mRenderer && "Texture renderer cannot be null!");
  assert(mTexture && "Texture cannot be null!");
    
  // Still check in release builds
  if (!mRenderer || !mTexture) return;

  SDL_FRect renderQuad{x, y, mWidth, mHeight};
  if (clip != nullptr)
  {
    renderQuad.w = clip->w;
    renderQuad.h = clip->h;
  }
  SDL_RenderTexture( mRenderer, mTexture, clip, &renderQuad );
}

void LTexture::free()
{
  if ( mTexture != nullptr )
  {
    SDL_DestroyTexture( mTexture );
    mTexture = nullptr;
  }
  mRenderer = nullptr;
  mWidth = 0;
  mHeight = 0;
}