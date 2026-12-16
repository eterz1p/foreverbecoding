#include <SDL3/SDL.h>
#include <assert.h>
#include "base_raw.h"
#include "base_dep.h"

typedef struct {
    SDL_Surface* surf_glyph_atlas;
    SDL_Texture* tex_glyph_atlas;
    i32 glyph_size;
    vec2_i32 glyph_uv[256];
} Tileset;

#define TILESET_DEFAULT_PATH "16x16-sb-ascii.png"
Tileset g_tileset_default;

internal bool tileset_load(Tileset* tileset, const char* path)
{
    assert(tileset);
    assert(path);

	tileset->surf_glyph_atlas = SDL_LoadPNG(path);
	if (tileset->surf_glyph_atlas) 
    {
        tileset->tex_glyph_atlas = SDL_CreateTextureFromSurface(g_renderer, tileset->surf_glyph_atlas);
        if (!tileset->tex_glyph_atlas) 
        {
            SDL_LogError(SDL_LOG_CATEGORY_ERROR,
                "Could not load spritesheet: %s\n", SDL_GetError());
            return false;
        }
        SDL_SetTextureScaleMode(tileset->tex_glyph_atlas, SDL_SCALEMODE_NEAREST);
	}
    else
    {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR,
           "Could not load spritesheet: %s\n", SDL_GetError());
        return false;
    }

    // NOTE(eter): For now assert every tileset is 256x256 and glyph is 16 in size.
    assert(tileset->tex_glyph_atlas->w == tileset->tex_glyph_atlas->h);
    assert(tileset->tex_glyph_atlas->w == 256);
    assert(tileset->tex_glyph_atlas->h == 256);
    i32 step_size = tileset->tex_glyph_atlas->w / 16;
    assert(step_size == 16);
    tileset->glyph_size = step_size;

    int curr = 0;
    for (int y = 0; y < tileset->tex_glyph_atlas->h; y+=step_size) {

        for (int x = 0; x < tileset->tex_glyph_atlas->w; x+=step_size) {

            tileset->glyph_uv[curr] = {x, y}; 
            curr++;

        }
    }
    return true;
}