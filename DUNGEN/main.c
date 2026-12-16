#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <time.h>
#include <fcntl.h>

#include <stdio.h>

#include "majrogue.h"

char running_state[256];

static void rnum_init(void);

static void rnum_init(void)
{
	time_t t = time(NULL);
	t ^= (getuid() << 16) | (getpid() & 0xFFFF);
#ifdef DEBUG
	t = 1234;
#endif
	initstate(t, running_state, 256);
}

static int get_terrain_char(enum tile_type tile)
{
  switch (tile)
  {
    case FLOOR: return '.';
    case WALL: return '#';
    case DOOR: return '+';
    default: return '?';
  }
}

#define PLACE_DOORS

int main(int argc, char* args[])
{
	rnum_init();
	dungeon_generate();

	for (int i = 0; i < DUN_SIZE; i++) {
		for (int j = 0; j < DUN_SIZE; j++) {
			printf("%c", get_terrain_char(maptiles[i][j]));
		}
		putchar('\n');
	}

	fflush(stdout);
  	return 0;
}
