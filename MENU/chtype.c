#include <ncurses.h>

int main() {
    initscr();
    start_color();
    
    init_pair(1, COLOR_RED, COLOR_BLACK);
    init_pair(2, COLOR_WHITE, COLOR_BLUE);
    
    // Various styled characters
    chtype chars[] = {
        'H' | A_BOLD,
        'E' | COLOR_PAIR(1),
        'L' | A_UNDERLINE,
        'L' | A_REVERSE,
        'O' | COLOR_PAIR(2) | A_BOLD,
        ' ',
        'W' | A_BLINK,
        'O' | A_DIM,
        'R' | A_STANDOUT,
        'L' | COLOR_PAIR(1) | A_BOLD,
        'D' | A_UNDERLINE,
        0
    };
    
    addchstr(chars);
    refresh();
    getch();
    endwin();
    
    return 0;
}
