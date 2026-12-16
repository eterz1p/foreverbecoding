#include<SDL3/SDL_main.h>
#include<cstdlib>
#include"App.h"
int main( int argc, char* argv[] )
{
	Chank::App game;
	if (!game.init())
	{
		return EXIT_FAILURE;
	}
	if (!game.loadMedia())
	{
		return EXIT_FAILURE;
	}
	game.run();
	return EXIT_SUCCESS;
}