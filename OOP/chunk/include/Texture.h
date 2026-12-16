#pragma once
#include<SDL3_image/SDL_image.h>
#include<string>
#include<cassert>

class LTexture
{
public:
  LTexture();
  ~LTexture();

  bool loadFromFile(SDL_Renderer* renderer, std::string path);
  void render(float x, float y, SDL_FRect* clip = nullptr);
  void free();

  float getWidth() const { return mWidth; }
  float getHeight() const { return mHeight; }

private:
  float mWidth;
  float mHeight;
  SDL_Texture* mTexture;
  SDL_Renderer* mRenderer;
};