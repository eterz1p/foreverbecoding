#pragma once
#include<SDL3/SDL_mouse.h>
#include<SDL3/SDL_events.h> 

namespace Chank {

class Camera
{
public:
  Camera(int z_level = 32) : mCurrentZLevel(z_level) {}

  void moveUp();
  void moveDown();
  void drag();

  int getZLevel() const { return mCurrentZLevel; }
  float getCameraX() const { return cameraX; }
  float getCameraY() const { return cameraY; }

  void updateDragStart(const SDL_MouseButtonEvent& event);

private:
  int mCurrentZLevel;
  float cameraX = 0;
  float cameraY = 0;
  float dragStartX{};
  float dragStartY{};
};
}
