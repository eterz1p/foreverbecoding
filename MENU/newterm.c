#include <ncurses.h>
#include <stdio.h>

int main() {
    FILE *logfile = fopen("output.log", "w");
    
    // Create screen writing to file
    SCREEN *file_screen = newterm(NULL, logfile, stdin);
    if (file_screen == NULL) {
        printf("Failed to create terminal\n");
        return 1;
    }
        
    // Create normal screen
    SCREEN *normal_screen = newterm(NULL, stdout, stdin);
    
    // Write to file
    set_term(file_screen);
    printw("This message goes to the log file\n");
    refresh();
    
    // Write to stdout  
    set_term(normal_screen);
    printw("This appears on your terminal\n");
    printw("Press any key to exit...\n");
    refresh();
    getch();
    
    // Cleanup
    endwin();
    delscreen(file_screen);
    delscreen(normal_screen);
    fclose(logfile);
    
    return 0;
}
