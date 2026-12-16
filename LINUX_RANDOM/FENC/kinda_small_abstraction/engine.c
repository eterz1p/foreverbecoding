
// engine.c
#include <stdio.h>
#include <dlfcn.h>
#include "game_api.h"

int main() {
    void* handle = dlopen("./game_module.so", RTLD_NOW);
    if (!handle) {
        printf("dlopen failed: %s\n", dlerror());
        return 1;
    }

    game_export_t* (*GetGameAPI_func)(void);
    *(void**)(&GetGameAPI_func) = dlsym(handle, "GetGameAPI");
    if (!GetGameAPI_func) {
        printf("dlsym failed: %s\n", dlerror());
        return 1;
    }

    game_export_t* game = GetGameAPI_func();

    game->print_message("Hello from engine!");
    game->print_message("HELLO!");

    dlclose(handle);
    return 0;
}
