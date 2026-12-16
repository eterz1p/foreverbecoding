/* display.c */

#include <stdio.h>
#include <ncurses.h>
#include <panel.h>
#include <stddef.h>

#include "majrogue.h"

static WINDOW* world_window;
static PANEL* world_panel;

static WINDOW* menu_window;
static PANEL* menu_panel;

int display_update_world;
int display_update_menu;

static const int menu_window_size_y = 10;
static const int menu_window_size_x = 40;

static int get_terrain_char(enum tile_type tile);

// wclear(menu_window);
// wclear(world_window);
// // display_map_update = TRUE;    // These flags suggest you planned
// // display_menu_update = TRUE;   // conditional updates
// update_panels();
// doupdate();

// void display_update(void)
// {
//     // Clear windows if needed
//     if (display_world_update) {
//         wclear(world_window);
//         draw_world_content();        // Your game world drawing
//         wnoutrefresh(world_window);  // Stage window for update
//         display_world_update = FALSE;
//     }
    
//     if (display_menu_update) {
//         wclear(menu_window);
//         draw_menu_content();         // Your menu drawing
//         wnoutrefresh(menu_window);   // Stage window for update
//         display_menu_update = FALSE;
//     }
    
//     update_panels();                 // Update panel stack
//     doupdate();                     // Single efficient screen update
// }

int display_init(void)
{
  initscr();
  noecho();
  curs_set(0);
  keypad(stdscr, TRUE); /* for arrow keys */
  cbreak();
  menu_window = newwin(menu_window_size_y, menu_window_size_x, 0, 0);
  world_window = newwin(9, 17, 0, 0); /* 9 rows, 17 columns */
  menu_panel = new_panel(menu_window);
  world_panel = new_panel(world_window);
  wclear(menu_window);
  wclear(world_window);
  display_update_world = TRUE;
  display_update_menu = TRUE;
  update_panels();
  doupdate();
  return 0;
}

// void display_update()
// {
// }

void display_shutdown(void)
{
  del_panel(menu_panel);
  delwin(menu_window);
  menu_panel = NULL;
  menu_window = NULL;
  del_panel(world_panel);
  delwin(world_window);
  world_panel = NULL;
  world_window = NULL;
  endwin();
}

void display_draw_world(void)
{
  wclear(world_window);

  for (int i = 0; i < DUN_SIZE; i++)
  {
    for (int j = 0; j < DUN_SIZE; j++)
    {
      mvwaddch(world_window, i, j, get_terrain_char(maptiles[i][j]));
    }
  } 

  wnoutrefresh(world_window);

  update_panels();
  doupdate();
}

void display_draw_menu(void)
{
  // for (int i = 0; i < menu_window_size; i++)
  // {
  //   mvwhline(menu_window, i, 0, '#', menu_window_size);
  // }
  box(menu_window, 'X', 'B');
  wrefresh(menu_window);
  doupdate();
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

void input_get_string(char* buffer, size_t length)
{
  echo();
  curs_set(1);

  buffer[0] = '\0';
  mvwgetnstr(world_window,0, 0, buffer, length);

  curs_set(0);
  noecho();
}

enum game_cmd get_game_cmd(void)
{
  return GAME_MOVE_EAST;
}

enum menu_cmd get_menu_cmd(void)
{
  return MENU_GO_UP;
}

void input_wait(void)
{
  getch();
}

