#include <SDL3/SDL.h>
#include "glyph_list.h"
#include "base_raw.h"
#include "base_dep.h"

global SDL_Texture* g_texture_target_game;
global SDL_Texture* g_texture_target_hud;
global SDL_FRect g_game_dst_rect = {0.0f, 0.0f, 1024.0f, 1024.0f};
global SDL_FRect g_hud_dst_rect  = {1024.0f, 0.0f, 1024.0f, 512.0f};

internal void render_glyph(Tileset* tileset, Glyph glyph, SDL_FColor color, f32 x, f32 y, f32 scale)
{
    SDL_FRect src = {(f32)tileset->glyph_uv[glyph].x,
                     (f32)tileset->glyph_uv[glyph].y,
                     (f32)tileset->glyph_size,
                     (f32)tileset->glyph_size};       
    SDL_FRect dst = {x, 
                     y,
                     tileset->glyph_size*scale,
                     tileset->glyph_size*scale}; 
    SDL_SetTextureColorModFloat(tileset->tex_glyph_atlas, color.r, color.g, color.b);
    SDL_RenderTexture(g_renderer, tileset->tex_glyph_atlas, &src, &dst);   
}

internal void render_glyph_text(Tileset* tileset, SDL_FColor color, f32 x, f32 y, f32 scale, const char* text)
{
    const char* p = text;
    while (*p != '\0') 
    {
        if (*p != ' ') 
        {
            Glyph glyph = (Glyph)*p;
            render_glyph(tileset, glyph, color, x, y, scale);
        }
        x+=tileset->glyph_size*scale;
        p++;
    }
}

internal void render_game_to_target(GameState* game)
{
    SDL_SetRenderTarget(g_renderer, g_texture_target_game);
    SDL_SetRenderDrawColorFloat(g_renderer, 0.0f, 0.0f, 0.0f, 0.0f);
    SDL_RenderClear(g_renderer);

    // render walls
    for (int y = 0; y < game->map.size_h; y++)
    {
        for (int x = 0; x < game->map.size_w; x++)
        {
            tile_type tile = game->map.data[y*game->map.size_w+x];
            Glyph glyph;
            switch (tile)
            {
                case TILE_EMPTY:
                {
                    glyph = GLYPH_NULL;
                } break;
                case TILE_WALL_HARD:
                {
                    glyph = GLYPH_BLOCK_FULL;
                } break;
                case TILE_WALL_SOFT:
                {
                    glyph = GLYPH_SHADE_DARK;
                } break;
                default: { 
                    glyph = GLYPH_QUESTION;
                } break;
            }

            SDL_FColor color = {0.96f, 0.65f, 0.13f, 1.0f};
            f32 scale = 1.0f;
            i32 x_target = x*TILE_RENDER_SCALE;  
            i32 y_target = y*TILE_RENDER_SCALE;
            render_glyph(&g_tileset_default, glyph, color, x_target, y_target, scale);

        }
    } /* END FOR LOOP DRAWING WALLS */

    // render bombzz
    for (int i = 0; i < game->map.bomb_count; i++)
    {
        Glyph glyph = GLYPH_SUN;
        SDL_FColor color = {1.0f, 0.0f, 0.0f, 1.0f};
        f32 scale = 1.0f;
        vec2_f32 render_pos = tile_to_screen_pos(game->map.bombz[i].pos_master); 
        render_glyph(&g_tileset_default, glyph, color, render_pos.x, render_pos.y, scale);
    }

    // render player/entities
    render_glyph(&g_tileset_default, GLYPH_FACE_WHITE, SDL_FColor{0.0f, 1.0f, 0.2f, 1.0f},
        game->player.pos_render.x, game->player.pos_render.y, 1.0f); 

    // render explosion particles.
    for (int i = 0; i < game->map.particle_count; i++)
    {
        Glyph glyph = GLYPH_BLOCK_FULL;
        SDL_FColor color = {1.0f, 0.2f, 0.0f, 1.0f};
        f32 scale = CLAMP(game->map.particles[i].lifetime, 0.0f, 1.0f);
        f32 particle_render_size = TILE_RENDER_SCALE*scale;
        vec2_f32 render_pos = tile_to_screen_pos(game->map.particles[i].pos_master); 
        render_pos.x+=(TILE_RENDER_SCALE-particle_render_size)/2;
        render_pos.y+=(TILE_RENDER_SCALE-particle_render_size)/2;
        render_glyph(&g_tileset_default, glyph, color, render_pos.x, render_pos.y, scale);
    }
}

#define RENDER_TEXT_BUFFER_MAX (64)
internal void render_hud_to_target(GameState* game)
{
    SDL_SetRenderTarget(g_renderer, g_texture_target_hud);
    SDL_SetRenderDrawColorFloat(g_renderer, 0.0f, 0.0f, 0.0f, 1.0f);
    SDL_RenderClear(g_renderer);

    char buf[RENDER_TEXT_BUFFER_MAX];
    SDL_FColor white = {1.0f, 1.0f, 1.0f, 1.0f};
    float y = 0.0f;

#define HUD_LINE(fmt, ...) \
    snprintf(buf, sizeof(buf), fmt, ##__VA_ARGS__); \
    render_glyph_text(&g_tileset_default, white, 0.0f, y, 1.0f, buf); \
    y += 16.0f;

    HUD_LINE("MASTER: X:%d Y:%d",     game->player.pos_master.x, game->player.pos_master.y)
    HUD_LINE("TARGET: X:%d Y:%d",     game->player.pos_moving_to.x, game->player.pos_moving_to.y)
    HUD_LINE("RENDER: X:%.2f Y:%.2f", game->player.pos_render.x, game->player.pos_render.y)
    HUD_LINE("SWITCH: %.2f",          game->player.tile_switch_progress)
    HUD_LINE("MOVE CD: %.2f",         game->player.cooldown_move_left)
    HUD_LINE("BOMB CD: %.2f",         game->player.cooldown_bomb_left)
    HUD_LINE("FPS: %u", g_fps);

#undef HUD_LINE
}

internal void render_notification(void)
{
    render_glyph_text(&g_tileset_default,
                       g_game_notification.color,
                       g_game_notification.pos.x,
                       g_game_notification.pos.y,
                       2.5f,
                       g_game_notification.msg);
}

internal void render_texture_targets_to_screen(void)
{
    SDL_SetRenderTarget(g_renderer, NULL);
    SDL_SetRenderDrawColorFloat(g_renderer, 0.0f, 0.0f, 0.0f, 0.0f);
    SDL_RenderClear(g_renderer);
    SDL_RenderTexture(g_renderer, g_texture_target_game, NULL, &g_game_dst_rect);
    SDL_RenderTexture(g_renderer, g_texture_target_hud, NULL, &g_hud_dst_rect);
}

internal void render_game(GameState* game, f32 dt)
{
    render_game_to_target(game);
    render_hud_to_target(game);
    render_texture_targets_to_screen();

    // render game logo.
    SDL_FColor logo_color = {1.0f, 0.5f, 1.0f, 1.0f};
    render_glyph_text(&g_tileset_default, logo_color, 0.0f, 1035.0f, 2.0f, "Bomberouge v0.3");
    
    if (g_game_notification.time_left > 0.0f)
    {
        render_notification(); // NOTE: Should the renderer tick time?
        g_game_notification.time_left = MAX(0.0f, g_game_notification.time_left - dt);
    }

    SDL_RenderPresent(g_renderer);
}
