#include "base/base_raw.h"
#include "base/base_types.h"
#include "base/base_math.h"
#include "base/base_random.h"

#define FNL_IMPL
#include "FastNoiseLite/FastNoiseLite.h"

// 2^16 = 65536 bytes
#define CHUNK_X (16)
#define CHUNK_Y (256)
#define CHUNK_Z (16)
#define BLOCKS_IN_CHUNK (CHUNK_X*CHUNK_Y*CHUNK_Z)

// kinda cool idea.
// uint64_t presence[16][256]
enum 
{
    BLOCK_TYPE_AIR = 0,
    BLOCK_TYPE_DIRT,
    BLOCK_TYPE_GRASS,
    BLOCK_TYPE_STONE,

    BLOCK_TYPE_COUNT
};

enum
{
    BLOCK_SIDE_X_MINUS = 0,
    BLOCK_SIDE_X_PLUS,
    BLOCK_SIDE_Y_MINUS,  
    BLOCK_SIDE_Y_PLUS,
    BLOCK_SIDE_Z_MINUS, 
    BLOCK_SIDE_Z_PLUS,

    BLOCK_SIDE_COUNT
};

// NORMALS UNDERCOVER
global_variable vec3_i32 g_lookup_block_offsets[BLOCK_SIDE_COUNT] =
{
    {-1,  0,  0}, // BLOCK_SIDE_X_MINUS
    { 1,  0,  0}, // BLOCK_SIDE_X_PLUS
    { 0, -1,  0}, // BLOCK_SIDE_Y_MINUS
    { 0,  1,  0}, // BLOCK_SIDE_Y_PLUS
    { 0,  0, -1}, // BLOCK_SIDE_Z_MINUS
    { 0,  0,  1}, // BLOCK_SIDE_Z_PLUS
};

// readability?
// struct chunk_coords
// {
//     int32_t x;
//     int32_t z;
// };

// pls use this one ...
struct WorldGridPos
{
    int32_t x;
    int32_t z;
};

struct Chunk
{
    uint8_t blocks[CHUNK_X][CHUNK_Z][CHUNK_Y]; 
    WorldGridPos world_grid_pos;
};

struct ChunkGen
{
    fnl_state noise;
    bool_u32 initialized;
    int32_t seed_initial;
};

bool_u32 chunk_gen_noise_init(ChunkGen* gen, int32_t seed)
{
    assert(gen);

    gen->noise = fnlCreateState();
    gen->noise.noise_type = FNL_NOISE_OPENSIMPLEX2;
    gen->noise.seed = seed; 

    gen->initialized = 1;
    gen->seed_initial = seed;

    return 1;
}

struct ChunkGenerator
{
    bool_u32 initialized;
    uint32_t seed; // <- it's constantly processed
    uint32_t seed_initial; // <- cache of the initial one 
};

bool_u32 chunk_generator_initialize(ChunkGenerator* gen, uint32_t randomness_seed)
{  
    if (!gen || gen->initialized)
    {
        return (0);
    }

    gen->seed_initial = randomness_seed;
    gen->seed = randomness_seed; 

    gen->initialized = 1;
    return (1);
}

bool_u32 chunk_generate_at(ChunkGenerator* gen, Chunk* chunk, WorldGridPos at_pos)
{
    assert(gen);
    assert(chunk);
    
    if (!gen->initialized)
    {
        return (0);
    }

    chunk->world_grid_pos.x = at_pos.x;
    chunk->world_grid_pos.z = at_pos.z;

    uint32_t y_limit = random_range_uint32_t(&gen->seed, 96, 128);
    uint32_t block_type = random_range_uint32_t(&gen->seed, BLOCK_TYPE_DIRT, BLOCK_TYPE_COUNT - 1);

    for (int x = 0; x < CHUNK_X; x++)
    {
        for (int z = 0; z < CHUNK_Z; z++)
        {
            for (int y = 0; y < CHUNK_Y; y++)
            {
                if (y < y_limit)
                {
                    chunk->blocks[x][z][y] = block_type;
                }
                else
                {
                    chunk->blocks[x][z][y] = BLOCK_TYPE_AIR;
                }
            }
        }
    } 

    return (1);
}


//                                                 // TODO(eter): pass kinda world_gen_data?
// void generate_chunk_at(Chunk* chunk, chunk_coords world_grid_pos, uint32_t y_limit)
// {
//     assert(chunk);

//     chunk->world_grid_pos = world_grid_pos;

//     for (int x = 0; x < CHUNK_X; x++)
//     {
//         for (int z = 0; z < CHUNK_Z; z++)
//         {
//             for (int y = 0; y < CHUNK_Y; y++)
//             {
//                 if (y < y_limit)
//                 {
//                     chunk->blocks[x][z][y] = BLOCK_TYPE_STONE;
//                 }
//                 else
//                 {
//                     chunk->blocks[x][z][y] = BLOCK_TYPE_AIR;
//                 }
//             }
//         }
//     }   
// /*i love tinder*/
// }

// void generate_chunk_lim(Chunk* chunk, uint32_t y_limit)
// {
//     for (int x = 0; x < CHUNK_X; x++)
//     {
//         for (int z = 0; z < CHUNK_Z; z++)
//         {
//             for (int y = 0; y < CHUNK_Y; y++)
//             {
//                 if (y < y_limit)
//                 {
//                     chunk->blocks[x][z][y] = BLOCK_TYPE_GRASS;
//                 }
//                 else
//                 {
//                     chunk->blocks[x][z][y] = BLOCK_TYPE_AIR;
//                 }
//             }
//         }
//     }
// }

// void generate_chunk(Chunk* chunk)
// {
//     assert(chunk);

//     for (int x = 0; x < CHUNK_X; x++)
//     {
//         for (int z = 0; z < CHUNK_Z; z++)
//         {
//             for (int y = 0; y < CHUNK_Y; y++)
//             {
//                 if (y < 128)
//                 {
//                     chunk->blocks[x][z][y] = BLOCK_TYPE_DIRT;
//                 }
//                 else
//                 {
//                     chunk->blocks[x][z][y] = BLOCK_TYPE_AIR;
//                 }
//             }
//         }
//     }

//    // chunk->blocks[2][2][140] = BLOCK_TYPE_DIRT;
// }