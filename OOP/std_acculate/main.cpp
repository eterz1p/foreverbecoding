#include"Game.h"
#include<stdlib.h>
int main(int argc, char* argv[]) 
{
  Game game;
  if (!game.initialize()) 
  {
    return EXIT_FAILURE;
  }
  if (!game.loadAssets())
  {
    return EXIT_FAILURE;
  }
  game.run();
  return EXIT_SUCCESS;
}