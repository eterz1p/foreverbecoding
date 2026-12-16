#include <SDL3/SDL.h>
#include <SDL3/SDL_ttf.h>
#include <stdint.h>
#include <assert.h>
#include "../elog.h"

#define global static
#define internal static
#define local_persist static

typedef float f32;
typedef double f64;
typedef uint32_t bool_u32;

global int32_t window_width = 800;
global int32_t window_height = 600;
global bool_u32 g_running;
global SDL_Window* g_window;
global SDL_Renderer* g_renderer;
global TTF_TextEngine* g_text_engine;
global TTF_Font* g_iosevka_32;
global TTF_Font* g_iosevka_64;

int sdl_initialize(void)
{
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, 
            "Could not init sdl: %s\n", SDL_GetError());
        return (1);
    }

    if (!SDL_CreateWindowAndRenderer("Hello Chat", window_width, window_height, 0, &g_window, &g_renderer)) {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,
            "Couldn't create window and renderer: %s\n", SDL_GetError());
        return (1);
    }
    SDL_SetRenderVSync(g_renderer, 1);

    if (!TTF_Init()) {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,
            "Couldn't initialize SDL_ttf: %s\n", SDL_GetError());
        return (1);
    }

    g_text_engine = TTF_CreateRendererTextEngine(g_renderer);
    g_iosevka_32 = TTF_OpenFont("IosevkaCharon-Regular.ttf", 32);
    g_iosevka_64 = TTF_OpenFont("IosevkaCharon-Regular.ttf", 64);
    assert(g_text_engine); // TODO: change this.
    assert(g_iosevka_32);
    assert(g_iosevka_64);

    return (0);
}

void sdl_deinitialize(void)
{
    TTF_DestroyRendererTextEngine(g_text_engine);
    TTF_Quit();

    SDL_DestroyRenderer(g_renderer);
    SDL_DestroyWindow(g_window);
    SDL_Quit();
}

SDL_FPoint get_window_center(void)
{
    return {window_width/2.0f, window_height/2.0f};
}

SDL_FPoint get_text_dimesnions(TTF_Font* font, const char* str)
{
    SDL_FPoint dims;
    int x = 0;
    int y = 0;
    TTF_GetStringSize(font, str, 0, &x, &y);
    dims.x = (float)x;
    dims.y = (float)y;
    return dims;
}

SDL_Texture* sdl_make_texture_target(int w, int h)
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