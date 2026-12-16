#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <math.h>
#include "assert.h"

#include "glyph_list.h"
#include "base_dep.h"
#include "base_raw.h"
#include "elog.h"

internal inline f32 lerp(f32 t, f32 start, f32 end)
{
    return start + t * (end-start);
}

//PLATFORM KINDA
#define TILE_RENDER_SCALE (16.0f)
global SDL_Window*   window;
global SDL_Renderer* renderer;
global SDL_Texture*  target_game;
global SDL_Texture*  target_hud;
global SDL_FRect game_dst_rect = {0.0f, 0.0f, 1024.0f, 1024.0f};
global SDL_FRect hud_dst_rect  = {1024.0f, 0.0f, 512.0f, 256.0f};

SDL_Texture* sdl_make_texture_target(int w, int h);
internal bool init_sdl(void);
internal void cleanup_sdl(void);

//INPUT
enum
{
    BUTTON_ENTER = 0,
    BUTTON_GRAVE,
    BUTTON_TAB,
    BUTTON_SPACE,

    BUTTON_Q,
    BUTTON_W,
    BUTTON_E,
    BUTTON_R,
    BUTTON_T,
    BUTTON_Y,

    BUTTON_NUM_1,
    BUTTON_NUM_2,
    BUTTON_NUM_3,
    BUTTON_NUM_4,
    BUTTON_NUM_5,
    BUTTON_NUM_6,
    BUTTON_NUM_7,
    BUTTON_NUM_8,
    BUTTON_NUM_9,
    BUTTON_NUM_0,

    BUTTON_COUNT
};

typedef struct {
    b8 numpad[BUTTON_COUNT];

} Input;

typedef struct {
    bool keys_pressed[BUTTON_COUNT];
    bool keys_released[BUTTON_COUNT];
    bool keys_held[BUTTON_COUNT];
} InputV2;

// TILESET
typedef struct {
    SDL_Surface* surf_glyph_atlas;
    SDL_Texture* tex_glyph_atlas;
    i32 glyph_size;
    vec2_i32 glyph_uv[256];
} Tileset;

internal bool tileset_load(Tileset* tileset, const char* path)
{
    assert(tileset);
    assert(path);

	tileset->surf_glyph_atlas = SDL_LoadPNG(path);
	if (tileset->surf_glyph_atlas) 
    {
        tileset->tex_glyph_atlas = SDL_CreateTextureFromSurface(renderer, tileset->surf_glyph_atlas);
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

// RENDERING
internal inline vec2_f32 tile_to_screen_pos(vec2_i32 tile_pos)
{
    vec2_f32 v;
    v.x = tile_pos.x * TILE_RENDER_SCALE;
    v.y = tile_pos.y * TILE_RENDER_SCALE;
    return v;
}

void render_glyph(Tileset* tileset, Glyph glyph, SDL_FColor color, f32 x, f32 y, f32 scale)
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
    SDL_RenderTexture(renderer, tileset->tex_glyph_atlas, &src, &dst);   
}

void render_glyph_text(Tileset* tileset, SDL_FColor color, f32 x, f32 y, f32 scale, const char* text)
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

// GAME
#define LEVEL_SIZE (16)
u8 level_data[LEVEL_SIZE*LEVEL_SIZE] =
{
    1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
    1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
    1,0,1,0,1,0,1,0,0,1,0,1,0,1,0,1,
    1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
    1,0,1,0,1,0,1,0,0,1,0,1,0,1,0,1,
    1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
    1,0,1,0,1,0,1,0,0,1,0,1,0,1,0,1,
    1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
    1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
    1,0,1,0,1,0,1,0,0,1,0,1,0,1,0,1,
    1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
    1,0,1,0,1,0,1,0,0,1,0,1,0,1,0,1,
    1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
    1,0,1,0,1,0,1,0,0,1,0,1,0,1,0,1,
    1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
    1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
};

typedef enum {
    TILE_EMPTY = 0,
    TILE_WALL_HARD,
    TILE_WALL_SOFT,
} Tile;

typedef struct {
    Tile data[LEVEL_SIZE*LEVEL_SIZE];
    i32  size_w;
    i32  size_h;
} Map;

typedef struct {
    vec2_f32 pos_render;
    vec2_i32 pos_master;
    vec2_i32 pos_moving_to;
    f32      tile_switch_progress; // 0.0f to 1.0f
    f32      cooldown_move_left;
    f32      cooldown_bomb_left;
} Player; // entitiy.

typedef struct {
    vec2_f32 pos_render;
    vec2_i32 pos_master;
    f32      time_to_boom;
} Bomb;

void player_init(Player* player, vec2_i32 pos)
{
    assert(player);
    player->pos_master = pos;
    player->pos_moving_to = pos;
    player->pos_render = tile_to_screen_pos(pos);
    player->cooldown_move_left = 0.0f;
    player->cooldown_bomb_left = 0;
    player->tile_switch_progress = 1.0f;
}

void player_tick_cooldown(Player* player, f32 dt)
{
    if (player->cooldown_move_left > 0.0f) 
    {
        player->cooldown_move_left = MAX(0.0f, player->cooldown_move_left - dt);
    }
    if (player->cooldown_bomb_left > 0.0f)
    {
        player->cooldown_bomb_left = MAX(0.0f, player->cooldown_bomb_left - dt);
    }
}

void bombs_tick_countdown(Bomb* bombs, u32 bomb_count)
{

}

vec2_i32 get_input_direction(Input input) {
    vec2_i32 dir = {0, 0};

    if      (input.numpad[BUTTON_NUM_2]) { dir.x =  0; dir.y =  1; }
    else if (input.numpad[BUTTON_NUM_8]) { dir.x =  0; dir.y = -1; }
    else if (input.numpad[BUTTON_NUM_4]) { dir.x = -1; dir.y =  0; }
    else if (input.numpad[BUTTON_NUM_6]) { dir.x =  1; dir.y =  0; }
    else if (input.numpad[BUTTON_NUM_1]) { dir.x = -1; dir.y =  1; }
    else if (input.numpad[BUTTON_NUM_3]) { dir.x =  1; dir.y =  1; }
    else if (input.numpad[BUTTON_NUM_7]) { dir.x = -1; dir.y = -1; }
    else if (input.numpad[BUTTON_NUM_9]) { dir.x =  1; dir.y = -1; }

    return dir;
}

void load_level(u8* level_data, i32 level_size_w, i32 level_size_h, Map* map)
{
    assert(map); 
    assert(level_data);
    for (int i = 0; i < level_size_w*level_size_h; i++) {
        map->data[i] = (Tile)level_data[i];
    }
    map->size_w = level_size_w;
    map->size_h = level_size_h;
}

#define MOVE_SPEED (10.0f)
#define COOLDOWN_MOVE (0.2f) // s 
#define COOLDOWN_BOMB (0.5f) // s
#define MAX_BOMBZ (100)

global Input input;
global InputV2 input_v2;
global Tileset tileset;
global Map map;
global Player player;
global Bomb bombs[MAX_BOMBZ];
global u32  bomb_count;
global bool running;

int main(int argc, char *argv[])
{
	UNUSED(argc);
	UNUSED(argv);

    if (!init_sdl()) {
        return 1;
    }

    target_game = sdl_make_texture_target(256, 256);
    target_hud = sdl_make_texture_target(256, 128);
    assert(target_game);
    assert(target_hud);
    if (!tileset_load(&tileset, "16x16-sb-ascii.png")) {
        elog_s("Tileset load fail!");
        return 1;        
    }

    load_level(level_data, LEVEL_SIZE, LEVEL_SIZE, &map);
    player_init(&player, vec2_i32{1, 1});

    f32 delta_time;
    u32 frames = 0;
    Uint64 time_now;
    Uint64 time_prev = SDL_GetTicks();
    Uint64 prev_frame_time = time_prev;
	running = true;
    while (running) 
    {
        time_now = SDL_GetTicks();
        Uint64 delta_ms = time_now - time_prev;
        delta_time = (f32)delta_ms / 1000.0f;
        time_prev = time_now;
        frames++;
        if (time_now - prev_frame_time >= 1000) {
#if 0 // log frame time
            elog_d(frames);
            elog_f(delta_time);
#endif
            frames = 0;
            prev_frame_time = time_now;
        }


        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT) 
            {
                running = false;
            }

            if (event.type == SDL_EVENT_KEY_DOWN)
            {
                if (event.key.key == SDLK_ESCAPE)
                {
                    running = false;
                }
                if (event.key.key >= SDLK_KP_1 && event.key.key <= SDLK_KP_0)
                {
                    input.numpad[event.key.key-SDLK_KP_1] = b8_TRUE;
                }
                if (event.key.key == SDLK_SPACE)
                {
                    input.numpad[BUTTON_SPACE] = b8_TRUE;
                }
            }
        }
        const bool* keyboard_state = SDL_GetKeyboardState(NULL);
        for (i32 i = SDL_SCANCODE_KP_1; i <= SDL_SCANCODE_KP_0; i++)
        {
            int remap = (i-SDL_SCANCODE_KP_1) + BUTTON_NUM_1;
            input_v2.keys_held[remap] = keyboard_state[i];
        }


        player_tick_cooldown(&player, delta_time);
        bombs_tick_countdown(bombs, bomb_count);

        vec2_i32 dir = get_input_direction(input);
        if (dir.x != 0 || dir.y != 0)
        {
            if (player.tile_switch_progress >= 1.0f && player.cooldown_move_left == 0.0f)
            {
                vec2_i32 new_pos = {player.pos_master.x + dir.x, player.pos_master.y + dir.y};
                Tile destination_tile = map.data[new_pos.x*map.size_w+new_pos.y];
                if (destination_tile == TILE_EMPTY)
                {
                    player.cooldown_move_left = COOLDOWN_MOVE;
                    player.pos_moving_to = new_pos;
                    player.tile_switch_progress = 0.0f;
                }
            }
        }

        if (input.numpad[BUTTON_SPACE])
        {
            if (player.cooldown_bomb_left == 0.0f)
            {
                player.cooldown_bomb_left = COOLDOWN_BOMB;
                elog_s("Bomb has been planted!");
            }
        }


        if (player.tile_switch_progress < 1.0f)
        {
            vec2_f32 screen_started_from = tile_to_screen_pos(player.pos_master);
            vec2_f32 screen_heading_to   = tile_to_screen_pos(player.pos_moving_to);
            f32 lerp_result_x = lerp(player.tile_switch_progress, screen_started_from.x, screen_heading_to.x);
            f32 lerp_result_y = lerp(player.tile_switch_progress, screen_started_from.y, screen_heading_to.y);
            player.pos_render.x = lerp_result_x;
            player.pos_render.y = lerp_result_y;

            player.tile_switch_progress += MOVE_SPEED * delta_time; 

            if (player.tile_switch_progress >= 1.0f)
            {
                player.pos_master = player.pos_moving_to;
                player.pos_render = tile_to_screen_pos(player.pos_master);
                player.tile_switch_progress = 1.0f;
            }

        }


        /* RENDER */
        // render game.
        SDL_SetRenderTarget(renderer, target_game);
        SDL_SetRenderDrawColorFloat(renderer, 0.0f, 0.0f, 0.0f, 0.0f);
        SDL_RenderClear(renderer);
        
        // Render map
        for (int y = 0; y < map.size_h; y++)
        {
            for (int x = 0; x < map.size_w; x++)
            {
                Tile tile = map.data[y*map.size_w+x];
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
                render_glyph(&tileset, glyph, color, x_target, y_target, scale);
            }
        }

        // render player.
        render_glyph(&tileset, GLYPH_FACE_WHITE, SDL_FColor{0.0f, 1.0f, 0.2f, 1.0f}, player.pos_render.x, player.pos_render.y, 1.0f); 

        // render hud.
        SDL_SetRenderTarget(renderer, target_hud);
        SDL_SetRenderDrawColorFloat(renderer, 0.0f, 0.0f, 0.0f, 1.0f);
        SDL_RenderClear(renderer);
        render_glyph_text(&tileset, SDL_FColor{1.0f, 1.0f, 1.0f, 1.0f}, 0.0f, 0.0f, 1.0f, "Bomberouge v0.01");


        // draw textures to window.
        SDL_SetRenderTarget(renderer, NULL);
        SDL_SetRenderDrawColorFloat(renderer, 0.0f, 0.0f, 0.0f, 0.0f);
        SDL_RenderClear(renderer);
        SDL_RenderTexture(renderer, target_game, NULL, &game_dst_rect);
        SDL_RenderTexture(renderer, target_hud, NULL, &hud_dst_rect);

        // Draw filled red rectangle
        // SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        // SDL_FRect rect = { 500, 100, 200, 150 };  // x, y, w, h
        // SDL_RenderFillRect(renderer, &rect);

        SDL_RenderPresent(renderer);

        MEMZERO(input_v2);
        MEMZERO(input);
    }
    //cleanup_resources();
    cleanup_sdl();
	return 0;
}

internal bool init_sdl(void)
{
 	SDL_Init(SDL_INIT_VIDEO); 

	window = SDL_CreateWindow("Bomberogue", 1920, 1080, 0);
    if (!window) {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Could not create window: %s\n", SDL_GetError());
        return false;
    }

    renderer = SDL_CreateRenderer(window, NULL);
    if (!renderer) {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Could not create renderer: %s\n", SDL_GetError());
        return false;
    }
    SDL_SetRenderVSync(renderer, 1);

    return true;
}

SDL_Texture* sdl_make_texture_target(int w, int h)
{
    SDL_Texture* target_texture = SDL_CreateTexture(renderer,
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
        return target_texture;
    }
}

internal void cleanup_sdl(void)
{
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}