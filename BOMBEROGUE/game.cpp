#include "base_raw.h"
#include "base_dep.h"
#include <assert.h>
#include "elog.h"

#define MAX_BOMBZ (1<<10)
#define MAX_PARTICLES (1<<10)
#define BOMB_EXPLOSION_RANGE (8)
#define MOVE_SPEED (10.0f)
#define BOMB_DETONATION_TIME (2.0f) // s
#define SPREAD_TIME (0.03f) // s
#define PARTICLE_LIFETIME (2.2f) // s
#define COOLDOWN_MOVE (0.2f) // s 
#define COOLDOWN_BOMB (0.5f) // s

#define NOTIFY_POST(msg, duration, color) notification_post((msg), (color), vec2_f32{600.0f, 1035.0f}, (duration))

internal inline f32 lerp(f32 t, f32 start, f32 end)
{
    return start + t * (end-start);
}

internal inline u64 index_into_array_from_descrete_position(u32 region_stride, vec2_i32 pos)
{
    return region_stride*pos.y+pos.x;
}

internal inline bool pos_in_region_bounds(vec2_i32 pos, u32 size_w, u32 size_h)
{
    // NOTE: Beware of -1 regions should be 0 indexed.
    return (pos.x >= 0 && pos.x <= size_w-1 && pos.y >= 0 && pos.y <= size_h-1);
}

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
} tile_type;

typedef struct {
    vec2_f32 pos_render; // NOTE: Unused
    vec2_i32 pos_master;
    f32 time_to_boom;
    u32 explosion_range;
} Bomb;

typedef struct {
    vec2_f32 pos_render; // NOTE: Unused
    vec2_i32 pos_master;
    vec2_i32 spread_dir;
    u32 spread_left;
    f32 lifetime;
    f32 time_left_to_spread;
    bool is_master;
    bool already_spread;
} ExplosionParticle;

typedef struct {
    tile_type data[LEVEL_SIZE*LEVEL_SIZE];
    Bomb bombz[MAX_BOMBZ];
    ExplosionParticle particles[MAX_PARTICLES];
    u32 particle_count;
    u32 bomb_count;
    u32 size_w;
    u32 size_h;
} Map;

typedef struct {
    vec2_f32 pos_render;
    vec2_i32 pos_master;
    vec2_i32 pos_moving_to;
    f32      tile_switch_progress; // 0.0f to 1.0f
    f32      cooldown_move_left;
    f32      cooldown_bomb_left;
} Player; // entitiy.

// idiomatic C++
// struct Gosc
// {
//     int x = 1;
//     int y = 1;
//     int count = 0;
// };

typedef struct {
    Player player;
    Map map;
    u32 fps;
    bool bomb_should_be_placed;
} GameState;

GameState g_game;

// TODO: Study free lists.
// https://blog.molecular-matters.com/2012/09/17/memory-allocation-strategies-a-pool-allocator/

void load_level(GameState* game, u8* level_data, i32 level_size_w, i32 level_size_h)
{
    assert(game); 
    assert(level_data);
    for (int i = 0; i < level_size_w*level_size_h; i++) {
        game->map.data[i] = (tile_type)level_data[i];
    }
    game->map.size_w = level_size_w;
    game->map.size_h = level_size_h;
}

vec2_i32 get_input_direction(void)
{
    vec2_i32 dir = {0, 0};

    // TODO: add movement vectors toogether
    if      (g_input.keys_held[BUTTON_NUM_2]) { dir.x =  0; dir.y =  1; }
    else if (g_input.keys_held[BUTTON_NUM_8]) { dir.x =  0; dir.y = -1; }
    else if (g_input.keys_held[BUTTON_NUM_4]) { dir.x = -1; dir.y =  0; }
    else if (g_input.keys_held[BUTTON_NUM_6]) { dir.x =  1; dir.y =  0; }
    else if (g_input.keys_held[BUTTON_NUM_1]) { dir.x = -1; dir.y =  1; }
    else if (g_input.keys_held[BUTTON_NUM_3]) { dir.x =  1; dir.y =  1; }
    else if (g_input.keys_held[BUTTON_NUM_7]) { dir.x = -1; dir.y = -1; }
    else if (g_input.keys_held[BUTTON_NUM_9]) { dir.x =  1; dir.y = -1; }

    return dir;
}

internal void player_make_default_at(Player* player, vec2_i32 pos)
{
    if (!player) 
    {
        return;
    }
    player->pos_master = pos;
    player->pos_moving_to = pos;
    player->pos_render = tile_to_screen_pos(pos);
    player->cooldown_move_left = 0.0f;
    player->cooldown_bomb_left = 0;
    player->tile_switch_progress = 1.0f;
}

internal bool game_init(GameState* game)
{
    assert(game);
    load_level(game, level_data, LEVEL_SIZE, LEVEL_SIZE);
    vec2_i32 pos = {1, 1};
    player_make_default_at(&game->player, pos);
    return true;
}

internal void spaw_master_explosion_particle(Map* map, vec2_i32 pos, u32 explosion_range)
{
    assert(map->particle_count < MAX_PARTICLES);
    map->particles[map->particle_count].is_master = true;
    map->particles[map->particle_count].already_spread = false;
    map->particles[map->particle_count].pos_master = pos;
    map->particles[map->particle_count].spread_dir = vec2_i32{0, 0};
    map->particles[map->particle_count].spread_left = explosion_range;
    map->particles[map->particle_count].lifetime = PARTICLE_LIFETIME;
    map->particles[map->particle_count].time_left_to_spread = 0.0f;
    map->particle_count++;
}

internal void spaw_descendant_explosion_particle(Map* map, vec2_i32 pos, u32 explosion_range, vec2_i32 spread_dir)
{
    assert(map->particle_count < MAX_PARTICLES);
    map->particles[map->particle_count].is_master = false;
    map->particles[map->particle_count].already_spread = false;
    map->particles[map->particle_count].pos_master = pos;
    map->particles[map->particle_count].spread_dir = spread_dir;
    map->particles[map->particle_count].spread_left = explosion_range;
    map->particles[map->particle_count].lifetime = PARTICLE_LIFETIME;
    map->particles[map->particle_count].time_left_to_spread = SPREAD_TIME;
    map->particle_count++;
}

internal void place_bomb(Player* player, Map* map)
{
    player->cooldown_bomb_left = COOLDOWN_BOMB;
    map->bombz[map->bomb_count].pos_master = player->pos_master;
    map->bombz[map->bomb_count].time_to_boom = BOMB_DETONATION_TIME;
    map->bombz[map->bomb_count].explosion_range = BOMB_EXPLOSION_RANGE;
    map->bomb_count++;
}

internal void player_cooldowns_tick(Player* player, f32 dt)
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

internal void bombs_tick_countdown(Bomb* bombs, u32 bomb_count, f32 dt)
{
    for (int i = 0; i < bomb_count; i++)
    {
        bombs[i].time_to_boom = MAX(0.0f, bombs[i].time_to_boom - dt);
    }
}

internal void particles_tick(ExplosionParticle* particles, u32 particle_count, f32 dt)
{
    f32 dissipation_rate = dt*5.0f;
    for (int i = 0; i < particle_count; i++)
    {
        particles[i].lifetime = MAX(0.0f, particles[i].lifetime - dissipation_rate);
        particles[i].time_left_to_spread = MAX(0.0f, particles[i].time_left_to_spread - dt);
    }
}

internal void game_update(GameState* game, f32 delta_time)
{
    // gather input
    if (input_is_key_pressed(BUTTON_ESCAPE))
    {
        g_running = false;
    }
    vec2_i32 dir = get_input_direction();

    if (input_is_key_pressed(BUTTON_SPACE))
    {
        if (game->player.cooldown_bomb_left == 0.0f)
        {
            if (game->map.bomb_count < MAX_BOMBZ)
            {
                elog("Bomb has been planted!");
                game->bomb_should_be_placed = true;
            }
            else
            {
                elog("Too much bombzzzz");
            }
        }
    }

    // update.
    player_cooldowns_tick(&game->player, delta_time);
    bombs_tick_countdown(game->map.bombz, game->map.bomb_count, delta_time);
    particles_tick(game->map.particles, game->map.particle_count, delta_time);

    if (dir.x != 0 || dir.y != 0)
    {
        if (game->player.tile_switch_progress >= 1.0f && game->player.cooldown_move_left == 0.0f)
        {
            vec2_i32 new_pos = {game->player.pos_master.x + dir.x, game->player.pos_master.y + dir.y};
            u64 idx = index_into_array_from_descrete_position(game->map.size_w, new_pos);
            tile_type destination_tile = game->map.data[idx];
            if (destination_tile == TILE_EMPTY)
            {
                game->player.cooldown_move_left = COOLDOWN_MOVE;
                game->player.pos_moving_to = new_pos;
                game->player.tile_switch_progress = 0.0f;
            }
        }
    }

    if (game->bomb_should_be_placed)
    {
        place_bomb(&game->player, &game->map);
        game->bomb_should_be_placed = false;
    }

    // check for explosions.
    for (int i = 0; i < game->map.bomb_count;)
    {
        if (game->map.bombz[i].time_to_boom == 0.0f)
        {
            elog("EXPLOSION!");
            spaw_master_explosion_particle(&game->map, game->map.bombz[i].pos_master,
                                            game->map.bombz[i].explosion_range);

            // remove swap exploded bomb.
            game->map.bomb_count--;
            game->map.bombz[i].pos_master = game->map.bombz[game->map.bomb_count].pos_master;
            game->map.bombz[i].time_to_boom = game->map.bombz[game->map.bomb_count].time_to_boom;
            game->map.bombz[i].explosion_range = game->map.bombz[game->map.bomb_count].explosion_range;
        }
        else
        {
            i++;
        }
    }

    // propagate exposions.
    for (int i = 0; i < game->map.particle_count;)
    {
        if (game->map.particles[i].lifetime == 0.0f)
        {   
            // remove spaw with last particle.
            // basically keeps poping and swapping last element in place of i until false.
            game->map.particle_count--;
            game->map.particles[i].is_master = game->map.particles[game->map.particle_count].is_master;
            game->map.particles[i].lifetime = game->map.particles[game->map.particle_count].lifetime;
            game->map.particles[i].pos_master = game->map.particles[game->map.particle_count].pos_master;
            game->map.particles[i].spread_dir = game->map.particles[game->map.particle_count].spread_dir;
            game->map.particles[i].spread_left = game->map.particles[game->map.particle_count].spread_left;
            game->map.particles[i].already_spread = game->map.particles[game->map.particle_count].already_spread;
            game->map.particles[i].time_left_to_spread = game->map.particles[game->map.particle_count].time_left_to_spread;
        }   
        else
        {
            if (game->map.particles[i].spread_left > 0 &&
                !game->map.particles[i].already_spread &&
                game->map.particles[i].time_left_to_spread == 0.0f) 
            {
                u32 new_explosion_range = game->map.particles[i].spread_left-1; 
                if (game->map.particles[i].is_master)
                { // NOTE: this shoudl also probably check pos_contained...
                    i32 cos_table[] = {1, 0, -1, 0};
                    i32 sin_table[] = {0, 1, 0, -1};
                    for (int dir = 0; dir < 4; dir++)
                    {
                        vec2_i32 pos = {game->map.particles[i].pos_master.x+cos_table[dir],
                                        game->map.particles[i].pos_master.y+sin_table[dir]};
                        if (pos_in_region_bounds(pos, game->map.size_w, game->map.size_h))
                        {
                            u64 idx = index_into_array_from_descrete_position(game->map.size_w, pos);
                            if (!(game->map.data[idx] == TILE_WALL_HARD))
                            {
                                spaw_descendant_explosion_particle(&game->map,
                                            pos,
                                            new_explosion_range,
                                            vec2_i32{cos_table[dir], sin_table[dir]});
                            }
                        }
                        
                    }
                }
                else
                {
                    vec2_i32 pos = {game->map.particles[i].pos_master.x+game->map.particles[i].spread_dir.x,
                                    game->map.particles[i].pos_master.y+game->map.particles[i].spread_dir.y};
                    if (pos_in_region_bounds(pos, game->map.size_w, game->map.size_h))
                    {
                        u64 idx = index_into_array_from_descrete_position(game->map.size_w, pos);
                        if (!(game->map.data[idx] == TILE_WALL_HARD))
                        {
                            spaw_descendant_explosion_particle(&game->map, pos, new_explosion_range, game->map.particles[i].spread_dir);
                        }
                    }
                }   
                game->map.particles[i].already_spread = true;
            }
            
            i++;
        }
    }

    // check for explosion collisions with player
    for (int i = 0; i < game->map.particle_count; i++)
    {
        if (vec2_i32_is_equal(game->map.particles[i].pos_master, game->player.pos_master))
        {
            vec2_i32 pos = {1, 1};
            player_make_default_at(&game->player, pos);
            NOTIFY_POST("You died!", 2.5f, (SDL_FColor{1.0f, 0.0f, 0.0f, 0.0f}));
        }
    }


    // update animations kinda
    if (game->player.tile_switch_progress < 1.0f)
    {
        vec2_f32 screen_started_from = tile_to_screen_pos(game->player.pos_master);
        vec2_f32 screen_heading_to   = tile_to_screen_pos(game->player.pos_moving_to);
        f32 lerp_result_x = lerp(game->player.tile_switch_progress, screen_started_from.x, screen_heading_to.x);
        f32 lerp_result_y = lerp(game->player.tile_switch_progress, screen_started_from.y, screen_heading_to.y);
        game->player.pos_render.x = lerp_result_x;
        game->player.pos_render.y = lerp_result_y;

        game->player.tile_switch_progress += MOVE_SPEED * delta_time; 

        if (game->player.tile_switch_progress >= 1.0f)
        {
            game->player.pos_master = game->player.pos_moving_to;
            game->player.pos_render = tile_to_screen_pos(game->player.pos_master);
            game->player.tile_switch_progress = 1.0f;
        }
    }
}

// typedef enum {
//     ITEM_EMPTY = 0,
//     ITEM_BOMB,
//     ITEM_POWERUP,
// } item_type;

// typedef enum {
//     POWER_UP_SPEED = 0,
//     POWER_UP_STRENGHT,
// } powerup_type;

// typedef struct {
//     powerup_type kind;
// } PowerUp;

// typedef struct {
//     item_type type;
//     vec2_f32 pos_render;
//     vec2_i32 pos_master;
//     union {
//         Bomb bomb;
//         PowerUp power_up;
//     };
// } Item;

