#include <SDL3/SDL.h>
#include "base_raw.h"
#include "base_dep.h"

global SDL_Window* g_window;
global SDL_Renderer* g_renderer;
global i32 g_screen_width = 1920;
global i32 g_screen_height = 1080;
global bool g_running;

internal bool init_sdl(void)
{
 	SDL_Init(SDL_INIT_VIDEO); 

	g_window = SDL_CreateWindow(WINDOW_NAME, g_screen_width, g_screen_height, 0);
    if (!g_window) {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,
            "Could not create window: %s\n", SDL_GetError());
        return false;
    }

    g_renderer = SDL_CreateRenderer(g_window, NULL);
    if (!g_renderer) {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,
            "Could not create renderer: %s\n", SDL_GetError());
        return false;
    }
    SDL_SetRenderVSync(g_renderer, 1);

    return true;
}

internal void cleanup_sdl(void)
{
    SDL_DestroyRenderer(g_renderer);
    SDL_DestroyWindow(g_window);
    SDL_Quit();
}

internal SDL_Texture* sdl_make_texture_target(int w, int h)
{
    SDL_Texture* target_texture = SDL_CreateTexture(g_renderer,
    SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_TARGET, w, h);
    if (target_texture)
    {
        SDL_SetTextureScaleMode(target_texture, SDL_SCALEMODE_NEAREST);
        return target_texture;
    }
    else
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,
           "Could not create texture: %s\n", SDL_GetError());
        return NULL;
    }
}
