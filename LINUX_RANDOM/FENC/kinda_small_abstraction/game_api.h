// game_api.h
#ifndef GAME_API_H
#define GAME_API_H

typedef struct {
    int (*print_message)(const char* msg);
} game_export_t;

// function the engine will call to get game API
game_export_t* GetGameAPI(void);

#endif
