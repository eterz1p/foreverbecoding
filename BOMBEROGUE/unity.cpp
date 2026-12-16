#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <assert.h>

#include "base_raw.h"
#include "base_dep.h"
#include "base_io.h"
#include "elog.h"

#pragma GCC diagnostic ignored "-Wsign-compare"

#define WINDOW_NAME "Bomberouge"
#define TILE_RENDER_SCALE (16.0f)
#define MAX_NOTIFICATION_LEN (64)

u32 g_fps;

typedef struct {
    char msg[MAX_NOTIFICATION_LEN];
    SDL_FColor color;
    vec2_f32 pos;
    f32 time_left;
} GameNotification;
global GameNotification g_game_notification;

internal void notification_post(const char* msg, SDL_FColor color, vec2_f32 pos, f32 duration)
{
    if (g_game_notification.time_left <= 0.0f)
    {
        strncpy(g_game_notification.msg, msg, MAX_NOTIFICATION_LEN);
        g_game_notification.msg[MAX_NOTIFICATION_LEN-1] = '\0';
        g_game_notification.color = color;
        g_game_notification.pos = pos;
        g_game_notification.time_left = duration;
    }
} 

internal inline vec2_f32 tile_to_screen_pos(vec2_i32 tile_pos)
{
    vec2_f32 v;
    v.x = tile_pos.x * TILE_RENDER_SCALE;
    v.y = tile_pos.y * TILE_RENDER_SCALE;
    return v;
}

//#include "arena.cpp"
#include "platform_sdl.cpp"
#include "input.cpp"
#include "tileset.cpp"
#include "game.cpp"
#include "render.cpp"

internal void translate_events_to_input_pressed_released(SDL_Event* event)
{
    bool* correct_input_array = NULL;

    switch (event->type)
    {
        case SDL_EVENT_KEY_DOWN:
        {
            correct_input_array = g_input.keys_pressed;
        } break;
        case SDL_EVENT_KEY_UP:
        {
            correct_input_array = g_input.keys_released;
        } break;
        default: {
            UNREACHABLE(); // maybe? XD
        } break;
    }
    PERMA_ASSERT(correct_input_array); // maybe needed ?

    // numbers
    if (event->key.key >= SDLK_0 && event->key.key <= SDLK_9)
    {
        i32 remap = (event->key.key-SDLK_0)+BUTTON_0;
        correct_input_array[remap] = true;
    }
    // numbers but numpad
    if (event->key.key >= SDLK_KP_1 && event->key.key <= SDLK_KP_0)
    {
        i32 remap = (event->key.key-SDLK_KP_1)+BUTTON_NUM_1;
        correct_input_array[remap] = true;
    }
    // qwerty
    if (event->key.key == SDLK_Q) {correct_input_array[BUTTON_Q] = true;}
    if (event->key.key == SDLK_W) {correct_input_array[BUTTON_W] = true;}
    if (event->key.key == SDLK_E) {correct_input_array[BUTTON_E] = true;}
    if (event->key.key == SDLK_R) {correct_input_array[BUTTON_R] = true;}
    if (event->key.key == SDLK_T) {correct_input_array[BUTTON_T] = true;}
    if (event->key.key == SDLK_Y) {correct_input_array[BUTTON_Y] = true;}
    // enter,escape,grave,tab,space 
    if (event->key.key == SDLK_RETURN) {correct_input_array[BUTTON_ENTER] = true;}
    if (event->key.key == SDLK_ESCAPE) {correct_input_array[BUTTON_ESCAPE] = true;}
    if (event->key.key == SDLK_GRAVE) {correct_input_array[BUTTON_GRAVE] = true;}
    if (event->key.key == SDLK_TAB) {correct_input_array[BUTTON_TAB] = true;}
    if (event->key.key == SDLK_SPACE) {correct_input_array[BUTTON_SPACE] = true;}
}

internal void translate_kbstate_to_input_held(const bool* keyboard_state)
{
    for (i32 i = SDL_SCANCODE_KP_1; i <= SDL_SCANCODE_KP_0; i++)
    {
        int remap = (i-SDL_SCANCODE_KP_1) + BUTTON_NUM_1;
        g_input.keys_held[remap] = keyboard_state[i];
    }
    for (i32 i = SDL_SCANCODE_1; i <= SDL_SCANCODE_0; i++)
    {
        //NOTE: sdl/my button layout order issue, thats why this wierd piece of code.
        int remap = BUTTON_0;  
        if (i != SDL_SCANCODE_0)
        {
            remap = (i-SDL_SCANCODE_1) + BUTTON_1;
        }
        g_input.keys_held[remap] = keyboard_state[i];
    }
    if (keyboard_state[SDL_SCANCODE_Q]) {g_input.keys_held[BUTTON_Q]=true;}
    if (keyboard_state[SDL_SCANCODE_W]) {g_input.keys_held[BUTTON_W]=true;}
    if (keyboard_state[SDL_SCANCODE_E]) {g_input.keys_held[BUTTON_E]=true;}
    if (keyboard_state[SDL_SCANCODE_R]) {g_input.keys_held[BUTTON_R]=true;}
    if (keyboard_state[SDL_SCANCODE_T]) {g_input.keys_held[BUTTON_T]=true;}
    if (keyboard_state[SDL_SCANCODE_Y]) {g_input.keys_held[BUTTON_Y]=true;}

    if (keyboard_state[SDL_SCANCODE_RETURN]) {g_input.keys_held[BUTTON_ENTER]=true;}
    if (keyboard_state[SDL_SCANCODE_ESCAPE]) {g_input.keys_held[BUTTON_ESCAPE]=true;}
    if (keyboard_state[SDL_SCANCODE_GRAVE]) {g_input.keys_held[BUTTON_GRAVE]=true;}
    if (keyboard_state[SDL_SCANCODE_TAB]) {g_input.keys_held[BUTTON_TAB]=true;}
    if (keyboard_state[SDL_SCANCODE_SPACE]) {g_input.keys_held[BUTTON_SPACE]=true;}
}

internal bool load_n_perpare_assets(void)
{
    g_texture_target_game = sdl_make_texture_target(256, 256);
    g_texture_target_hud = sdl_make_texture_target(512, 256);
    bool ret = tileset_load(&g_tileset_default, TILESET_DEFAULT_PATH);
    assert(g_texture_target_game);
    assert(g_texture_target_hud);
    assert(ret);
    return true;
}

// TODO: Modifiable input, maybe a config file that you pass thru argv??

int main(int argc, char *argv[])
{
	UNUSED(argc);
	UNUSED(argv);

    if (!init_sdl()) {
        elog("init_sdl failed!");
        return 1;
    }

    load_n_perpare_assets();
    game_init(&g_game);

    f32 delta_time;
    u32 frames = 0;
    Uint64 time_now;
    Uint64 time_prev = SDL_GetTicks();
    Uint64 prev_frame_time = time_prev;
	g_running = true;
    while (g_running) 
    {
        time_now = SDL_GetTicks();
        Uint64 delta_ms = time_now - time_prev;
        delta_time = (f32)delta_ms / 1000.0f;
        time_prev = time_now;
        frames++;
        if (time_now - prev_frame_time >= 1000) {
            g_fps = frames;
            frames = 0;
            prev_frame_time = time_now;
        }

        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT) 
            {
                g_running = false;
            }
            if (event.type == SDL_EVENT_KEY_DOWN || event.type == SDL_EVENT_KEY_UP)
            {
                translate_events_to_input_pressed_released(&event);
            }
        }
        const bool* keyboard_state = SDL_GetKeyboardState(NULL);
        translate_kbstate_to_input_held(keyboard_state);

        game_update(&g_game, delta_time);
        render_game(&g_game, delta_time);

        input_zero_out();
    }

    cleanup_sdl();
	return 0;
}

