#include"Camera.h"

namespace Chank {
  void Camera::moveUp()
  {
    int newZlevel = mCurrentZLevel + 1;
    if (newZlevel > 64) 
    {
      return;
    }
    mCurrentZLevel = newZlevel;
  }

  void Camera::moveDown()
  {
    int newZlevel = mCurrentZLevel - 1;
    if (newZlevel < 0)
    {
      return;
    }
    mCurrentZLevel = newZlevel;
  }

  void Camera::updateDragStart(const SDL_MouseButtonEvent& event)
  {
    dragStartX = event.x;
    dragStartY = event.y;
  }

  void Camera::drag()
  {
    float mouseX, mouseY;
    SDL_GetMouseState(&mouseX, &mouseY);

    float dx = mouseX - dragStartX;
    float dy = mouseY - dragStartY;

    cameraX += dx;
    cameraY += dy;

    dragStartX = mouseX;
    dragStartY = mouseY;
  }
}
