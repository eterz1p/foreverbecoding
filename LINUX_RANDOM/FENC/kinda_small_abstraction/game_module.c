#include "game_api.h"
#include <stdio.h>

static int game_print_msg(const char* msg)
{
    printf("[GAME MODULE] %s\n", msg);
    return 0;
}

static game_export_t game_exports = {
     .print_message = game_print_msg, 
};

// this function is what the engine calls
game_export_t* GetGameAPI(void) {
    return &game_exports;
}
