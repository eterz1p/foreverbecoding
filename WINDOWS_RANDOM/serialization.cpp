#include <stdint.h>
#include <assert.h>
#include "../elog.h"

#define global_variable static

typedef uint32_t bool_u32;

struct Player
{
    int32_t hp;
    int32_t lvl;
    int32_t klasa;
};

struct World
{
    int32_t type;
    int32_t biome;
};

struct GameCtx
{
    Player p;
    World w;
};

#define FOURCC_A(fcc) (((fcc) >> 24) & 0xFF)
#define FOURCC_B(fcc) (((fcc) >> 16) & 0xFF)
#define FOURCC_C(fcc) (((fcc) >> 8)  & 0xFF)
#define FOURCC_D(fcc) (((fcc) >> 0)  & 0xFF)

global_variable uint32_t eter_fourcc = 'ESAV';

#pragma pack(push, 1)
struct VersionNumber
{
    uint16_t major;
    uint16_t minor;
};

struct SaveHeader
{
    uint32_t fourcc;
    VersionNumber version;
};

struct PlayerSaveData
{
    int32_t hp;
    int32_t lvl;
    int32_t klasa;
};

struct WorldSaveData
{
    int32_t type;
    int32_t biome;
};

struct SaveData
{
    SaveHeader header;
    PlayerSaveData player;
    WorldSaveData world;
};
#pragma pack(pop)

// make_save_data(savedata* sd, gamecontext* ctx);
// write_save_data(savedata* sd, const char* path);
// read_save_data(savedata* sd, const char* path);

// TODO(eter): http://www.catb.org/esr/structure-packing/

bool_u32 make_save_data(SaveData* sd, GameCtx* ctx)
{
    assert(sd);
    assert(ctx);

    sd->header.fourcc = eter_fourcc;
    sd->header.version = {1, 0};

    sd->player.hp = ctx->p.hp;
    sd->player.klasa = ctx->p.klasa;
    sd->player.lvl = ctx->p.lvl;

    sd->world.type = ctx->w.type;
    sd->world.biome = ctx->w.biome;

    return (1);
}

bool_u32 write_save_data(SaveData* sd, const char* path)
{

}

int main(void)
{
    GameCtx game = {0};
    game.p.hp = 100;
    game.p.klasa = 2;
    game.p.lvl = 69;
    game.w.biome = 1;
    game.w.type = 3;

    SaveData sd = {0};
    assert(make_save_data(&sd, &game));
    elog("[INFO]: Save success!");

    return 0;
}