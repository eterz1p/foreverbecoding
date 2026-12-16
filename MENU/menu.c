#include <ncurses.h>
#include <panel.h>
#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef bool         boolean;
typedef unsigned int selection;

int TERMINAL_LINES;
int TERMINAL_COLS;

typedef enum
{
  THEME_DEFAULT = 0, // standard terminal look
  THEME_MATRIX,      // green on black matrix style
  THEME_PINKY        // some sweet-ass pinky eye burner
} terminal_theme;

void get_terminal_center(int* center_y, int* center_x);
void get_window_center(WINDOW* win, int* center_y, int* center_x);
void refresh_terminal_size(void);
int themes_init(void);
int menu_init(void);

void new_game(void);
void load_game(void);
void fun_stuff(void);
void quit(void);
void run_credits(void);
void change_you_symbol(void);
void theme_change(void);

void new_game(void) { mvprintw(0, 0, "new_game"); }
void load_game(void) { mvprintw(0, 0, "load_game"); }
void fun_stuff(void) { mvprintw(0, 0, "fun_stuff"); }
void quit(void) { mvprintw(0, 0, "quit"); }

void run_credits(void) {}
void change_you_symbol(void) {}
void theme_change(void) {}

typedef struct {

  char text[32];        // text to be displayed on the item

  int cols, lines;      // dims (curses style)
  int pos_y, pos_x;     // positions realtive to window.

  void (*action)(void); // function to run when this item is selected.

} menuitem_t; 

typedef struct menu_s {

  char    name[32];           // name of a menu

  int cols, lines;            // dims (curses style)          
  int pos_y, pos_x;           // pos

  WINDOW* window;             // ncurses window and a 
  PANEL* panel;               // panel associated with it.

  struct menu_s*	prev_menu;	// previous menu
  
  menuitem_t*		menuitems;	  // menu items
  int		numitems;	            // # of menu items
  int   select_Idx;           // selected item

} menu_t;

menu_t MAIN_MENU = {0};

menuitem_t MAIN_MENU_ITEMS[] = {
  { "New game", 15, 3, 6, 15, new_game },
  { "Load game", 15, 3, 9, 15, load_game },
  { "Options", 15, 3, 12, 15, fun_stuff },
  { "Quit", 15, 3, 15, 15, quit },
};

boolean         inMenu;        // indicates if player in menu (game paused) (superglobal)
selection       menuSelection; // keeps track of selected menu item
menu_t*         current_menu;  // current menu that you're in
terminal_theme  theme;         // keeps track of selected theme

int themes_init(void)
{
  init_pair(THEME_MATRIX, COLOR_GREEN, COLOR_BLACK);
  init_pair(THEME_PINKY, COLOR_MAGENTA, COLOR_BLACK);
  return 0;
}

int menu_init(void)
{
  snprintf(MAIN_MENU.name, sizeof(MAIN_MENU.name), "%s", "Majrogue");

  MAIN_MENU.cols = 45;  
  MAIN_MENU.lines = 20;

  int center_y;
  int center_x;
  get_terminal_center(&center_y, &center_x);

  MAIN_MENU.pos_y = center_y - (MAIN_MENU.lines / 2);
  MAIN_MENU.pos_x = center_x - (MAIN_MENU.cols / 2);
  
  MAIN_MENU.window = newwin( MAIN_MENU.lines,
                             MAIN_MENU.cols,
                             MAIN_MENU.pos_y,
                             MAIN_MENU.pos_x );

  MAIN_MENU.panel = new_panel(MAIN_MENU.window);

  MAIN_MENU.prev_menu = NULL;

  MAIN_MENU.menuitems = MAIN_MENU_ITEMS;

  MAIN_MENU.numitems = 4;
  MAIN_MENU.select_Idx = 0;
  
  return 0;
}

int menu_cleanup(void)
{
  del_panel(MAIN_MENU.panel);
  delwin(MAIN_MENU.window);
  MAIN_MENU.panel = NULL;
  MAIN_MENU.window = NULL;
  return 0;
}

void get_terminal_center(int* center_y, int* center_x)
{
  refresh_terminal_size();
  *center_y = TERMINAL_LINES / 2;
  *center_x = TERMINAL_COLS / 2;
}

void get_window_center(WINDOW* win, int* center_y, int* center_x)
{
  int lines;
  int cols;
  getmaxyx(win, lines, cols);
  *center_y = lines / 2;
  *center_x = cols / 2;
}

void refresh_terminal_size(void) 
{
  getmaxyx(stdscr, TERMINAL_LINES, TERMINAL_COLS);
}

int main(int argc, char* argv[])
{
  (void)argc; // suppress warning
  (void)argv; // (for now at least)

  inMenu =             true;
  menuSelection =      0;
  current_menu =       &MAIN_MENU;
  theme =              THEME_PINKY;

	initscr();
  if (has_colors()) {
    start_color();  
    themes_init();
  }
	cbreak();
	noecho();
  curs_set(0);
	keypad(stdscr, TRUE);
  refresh_terminal_size();

  menu_init();

  int ch;
  while ((ch = getch()) != 'q')
  {
    if (ch == KEY_RESIZE) 
    {
      refresh_terminal_size();
      clrtoeol();
      mvprintw(0, 0, "%d, %d", TERMINAL_LINES, TERMINAL_COLS);
    }
    switch (ch)
    {
      case 'w':
        theme = THEME_PINKY;
      break;
      case 'd':
        theme = THEME_MATRIX;
      break;
      case 'a':
        current_menu->select_Idx++;
        if (current_menu->select_Idx > current_menu->numitems - 1) {
          current_menu->select_Idx = 0;
        }
      break;
      default: break;
    }


    int button_pos_y;
    int button_pos_x;
    int button_lines;
    int button_cols;

    wattron(current_menu->window ,COLOR_PAIR(theme));
    box(current_menu->window, ACS_VLINE, ACS_HLINE);

    for (int i = 0; i < current_menu->numitems; i++)
    {
      if (current_menu->select_Idx == i) 
      {
        wattroff(current_menu->window ,COLOR_PAIR(theme));
        wattron(current_menu->window ,COLOR_PAIR(THEME_DEFAULT));
      }

      button_pos_y = current_menu->menuitems[i].pos_y;
      button_pos_x = current_menu->menuitems[i].pos_x;
      button_lines = current_menu->menuitems[i].lines;
      button_cols = current_menu->menuitems[i].cols;

      mvwaddch(current_menu->window, button_pos_y, button_pos_x, ACS_ULCORNER);
      mvwhline(current_menu->window, button_pos_y, button_pos_x + 1, ACS_HLINE, button_cols - 2); 
      mvwaddch(current_menu->window, button_pos_y, button_pos_x + button_cols - 1, ACS_URCORNER);
      mvwvline(current_menu->window, button_pos_y + 1, button_pos_x, ACS_VLINE, button_lines - 2);
      mvwvline(current_menu->window, button_pos_y + 1, button_pos_x + button_cols - 1, ACS_VLINE, button_lines - 2);
      mvwaddch(current_menu->window, button_pos_y + button_lines - 1, button_pos_x, ACS_LLCORNER);
      mvwhline(current_menu->window, button_pos_y + button_lines - 1, button_pos_x + 1, ACS_HLINE, button_cols - 2);
      mvwaddch(current_menu->window, button_pos_y + button_lines - 1, button_pos_x + button_cols - 1, ACS_LRCORNER);

      int button_center_y = button_pos_y + (button_lines / 2);
      int button_center_x = button_pos_x + (button_cols / 2);

      mvwaddch(current_menu->window, button_center_y, button_center_x, ACS_BULLET);
      size_t len = strlen(current_menu->menuitems[i].text);
      mvwaddstr(current_menu->window, button_center_y, (button_center_x - (len / 2)), current_menu->menuitems[i].text);

      if (current_menu->select_Idx == i) {
        wattroff(current_menu->window ,COLOR_PAIR(THEME_DEFAULT));
        wattron(current_menu->window ,COLOR_PAIR(theme));
      }
    }

    wattroff(current_menu->window, COLOR_PAIR(theme));
    
    update_panels();
    doupdate();

  }

  menu_cleanup();
  endwin();

  return 0;
}
