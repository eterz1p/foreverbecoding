#include "base/base_raw.h"
#include "base/base_types.h"
#include "base/base_math.h"

#include <assert.h>

// // 2^16 = 65536 bytes
// #define CHUNK_X (16)
// #define CHUNK_Y (256)
// #define CHUNK_Z (16)
// #define BLOCKS_IN_CHUNK (CHUNK_X*CHUNK_Y*CHUNK_Z)

#define MAX_POSSIBLE_FLOATS_PER_BLOCK (6*6*3)
#define MAX_POSSIBLE_FLOATS_PER_CHUNK (BLOCKS_IN_CHUNK * MAX_POSSIBLE_FLOATS_PER_BLOCK)

#define CHUNK_MESHER_MINIMUM_MEM_TRESHOLD (MAX_POSSIBLE_FLOATS_PER_CHUNK*sizeof(float32))

// struct Face 
// {
//     vec3_f32 vertices[4];
//     vec2_f32 uv[4];
//     vec3_f32 normal;
// };

struct Vertex
{
    vec3_f32 pos;
    vec3_f32 normal; //NOTE(eter): You can do face_id optimization here
    vec2_f32 uv;
};

#define MESHBEAST_MAX_POSSIBLE_VERTICES_PER_BLOCK (6*4)
#define MESHBEAST_MAX_POSSIBLE_INDICES_PER_BLOCK (6*6)

#define MESHBEAST_MAX_POSSIBLE_VERTICES_PER_CHUNK \
(MESHBEAST_MAX_POSSIBLE_VERTICES_PER_BLOCK * BLOCKS_IN_CHUNK)

#define MESHBEAST_MAX_POSSIBLE_INDICES_PER_CHUNK \
(MESHBEAST_MAX_POSSIBLE_INDICES_PER_BLOCK * BLOCKS_IN_CHUNK)

#define MESHBEAST_MIN_REQUIRED_MEMORY_FOR_VERTICES \
(MESHBEAST_MAX_POSSIBLE_VERTICES_PER_CHUNK * sizeof(Vertex))

#define MESHBEAST_MIN_REQUIRED_MEMORY_FOR_INDICES \
(MESHBEAST_MAX_POSSIBLE_INDICES_PER_CHUNK * sizeof(uint32_t))

#define MESHBEAST_MIN_REQUIRED_MEMORY_TOTAL \
(MESHBEAST_MIN_REQUIRED_MEMORY_FOR_VERTICES + MESHBEAST_MIN_REQUIRED_MEMORY_FOR_INDICES)

// as a "passthrough" return
struct chunk_mesh_data
{
    Vertex* vertices;
    uint32_t* indices;
    uint32_t num_vertices;
    uint32_t num_indices;
};

struct meshbeast 
{
    Vertex* vertices;
    uint32_t* indices;
    uint32_t num_vertices;
    uint32_t num_indices;

    uint64_t minimum_mem_required; //NOTE(eter): Acts as a return for correct size as of now.
};

bool_u32 meshbeast_init(meshbeast* mesh_beast, void* memory, uint64_t memory_size)
{
    assert(memory);
    assert(mesh_beast);

    mesh_beast->minimum_mem_required = MESHBEAST_MIN_REQUIRED_MEMORY_TOTAL;

    if (memory_size < mesh_beast->minimum_mem_required)
    {
        return (0);
    }

    mesh_beast->vertices = (Vertex*)memory;

    uint8_t* ptr = (uint8_t*)memory;   
    ptr += MESHBEAST_MIN_REQUIRED_MEMORY_FOR_VERTICES;

    mesh_beast->indices = (uint32_t*)ptr;

    mesh_beast->num_vertices = 0;
    mesh_beast->num_indices = 0;

    return (1);
}

enum
{
    NORMAL_NEGATIVE_X = 0,
    NORMAL_POSITIVE_X,
    NORMAL_NEGATIVE_Y,
    NORMAL_POSITIVE_Y,
    NORMAL_NEGATIVE_Z,
    NORMAL_POSITIVE_Z,

    NORMAL_COUNT 
};

// enum
// {
//     UV_TOP_LEFT = 0,
//     UV_BOTTOM_LEFT,
//     UV_BOTTOM_RIGHT,
//     UV_TOP_RIGHT,

//     UV_COUNT
// };

#define ATLAS_SIZE (16)
#define ATLAS_SPRITE_SIZE (1.0f/16.0f)

chunk_mesh_data meshbeast_create_mesh_from_chunk(meshbeast* mesh_beast, Chunk* chunk)
{
    assert(mesh_beast);
    assert(chunk);

    local_persist vec3_f32 normals[NORMAL_COUNT] =
    {
        {-1.0f,  0.0f,  0.0f}, // NORMAL_NEGATIVE_X
        { 1.0f,  0.0f,  0.0f}, // NORMAL_POSITIVE_X
        { 0.0f, -1.0f,  0.0f}, // NORMAL_NEGATIVE_Y
        { 0.0f,  1.0f,  0.0f}, // NORMAL_POSITIVE_Y
        { 0.0f,  0.0f, -1.0f}, // NORMAL_NEGATIVE_Z
        { 0.0f,  0.0f,  1.0f} // NORMAL_POSITIVE_Z
    };

    local_persist vec4_i32 correct_points[NORMAL_COUNT] =
    {
        {2, 0, 1, 3}, // NORMAL_NEGATIVE_X
        {7, 5, 4, 6}, // NORMAL_POSITIVE_X
        {4, 5, 1, 0}, // NORMAL_NEGATIVE_Y
        {2, 3, 7, 6}, // NORMAL_POSITIVE_Y
        {6, 4, 0, 2}, // NORMAL_NEGATIVE_Z
        {3, 1, 5, 7} // NORMAL_POSITIVE_Z
    };

    // local_persist vec2_f32 face_uv[UV_COUNT]
    // {
    //     {0.0f, 1.0f}, // TOP_LEFT
    //     {0.0f, 0.0f}, // BOTTOM_LEFT
    //     {1.0f, 0.0f}, // BOTTOM_RIGHT
    //     {1.0f, 1.0f} // TOP_RIGHT
    // };

    // reset
    mesh_beast->num_vertices = 0;
    mesh_beast->num_indices = 0;

    for (int x = 0; x < CHUNK_X; x++)
    {
        for (int z = 0; z < CHUNK_Z; z++)
        {
            for (int y = 0; y < CHUNK_Y; y++)
            {
#if 0
                fprintf(stderr, "[X: %d, Y: %d, Z: %d]\n", x, y, z);
#endif
                if (chunk->blocks[x][z][y] != BLOCK_TYPE_AIR)
                {
                    uint8_t block_type = chunk->blocks[x][z][y] - 1; // - 1 cus 0 is air
                    uint32_t spritesheet_row = block_type / ATLAS_SIZE;
                    uint32_t spritesheet_column = block_type % ATLAS_SIZE;
                    float32 spritesheet_u = (float32)spritesheet_column*ATLAS_SPRITE_SIZE; 
                    float32 spritesheet_v = (float32)spritesheet_row*ATLAS_SPRITE_SIZE;
                    
                    float32 cube_center_x = (float32)x - (CHUNK_X / 2.0f) + 0.5f;
                    float32 cube_center_z = (float32)z - (CHUNK_Z / 2.0f) + 0.5f;
                    float32 cube_center_y = (float32)y - (CHUNK_Y / 2.0f) + 0.5f;
#if 0
                    elog_f(cube_center_x);
                    elog_f(cube_center_z);
                    elog_f(cube_center_y);
#endif
                    // point expansion
                    vec3_f32 block_vertices[8]; 
                    block_vertices[0] = vec3_f32{cube_center_x-0.5f, cube_center_y-0.5f, cube_center_z-0.5f}; 
                    block_vertices[1] = vec3_f32{cube_center_x-0.5f, cube_center_y-0.5f, cube_center_z+0.5f};
                    block_vertices[2] = vec3_f32{cube_center_x-0.5f, cube_center_y+0.5f, cube_center_z-0.5f};
                    block_vertices[3] = vec3_f32{cube_center_x-0.5f, cube_center_y+0.5f, cube_center_z+0.5f};

                    block_vertices[4] = vec3_f32{cube_center_x+0.5f, cube_center_y-0.5f, cube_center_z-0.5f};
                    block_vertices[5] = vec3_f32{cube_center_x+0.5f, cube_center_y-0.5f, cube_center_z+0.5f};
                    block_vertices[6] = vec3_f32{cube_center_x+0.5f, cube_center_y+0.5f, cube_center_z-0.5f};
                    block_vertices[7] = vec3_f32{cube_center_x+0.5f, cube_center_y+0.5f, cube_center_z+0.5f};

#if 0
                    for (int i = 0; i < 8; i++)
                    {
                        vec3_f32_debug_print(block_vertices[i]);
                    }
#endif
                    // Check each neighboring block
                    for (int side = 0; side < NORMAL_COUNT; side++)
                    {
                        vec3_i32 normal_dir;
                        normal_dir.x = (int32_t)normals[side].x; 
                        normal_dir.y = (int32_t)normals[side].y;
                        normal_dir.z = (int32_t)normals[side].z;

                        vec3_i32 neighbour = vec3_i32_add(vec3_i32{x, y, z}, normal_dir);

                        // if out of chunk boundries or there is no block.
                        // (if viable for a face creation basically)
                        if (neighbour.x < 0 || neighbour.x >= CHUNK_X ||
                            neighbour.z < 0 || neighbour.z >= CHUNK_Z ||
                            neighbour.y < 0 || neighbour.y >= CHUNK_Y ||
                            chunk->blocks[neighbour.x][neighbour.z][neighbour.y] == BLOCK_TYPE_AIR)
                        {
                            // NOTE(eter): Beware of y/z flip here !!!
                            mesh_beast->vertices[mesh_beast->num_vertices+0].pos = block_vertices[correct_points[side].v[0]];
                            mesh_beast->vertices[mesh_beast->num_vertices+1].pos = block_vertices[correct_points[side].v[1]];
                            mesh_beast->vertices[mesh_beast->num_vertices+2].pos = block_vertices[correct_points[side].v[2]];
                            mesh_beast->vertices[mesh_beast->num_vertices+3].pos = block_vertices[correct_points[side].v[3]];

                            // NOTE(eter): FACE ID OPTIMIZATION.
                            mesh_beast->vertices[mesh_beast->num_vertices+0].normal = normals[side];
                            mesh_beast->vertices[mesh_beast->num_vertices+1].normal = normals[side];
                            mesh_beast->vertices[mesh_beast->num_vertices+2].normal = normals[side];
                            mesh_beast->vertices[mesh_beast->num_vertices+3].normal = normals[side];

#if 0 
                            mesh_beast->vertices[mesh_beast->num_vertices+0].block_type = chunk->blocks[x][z][y];
                            mesh_beast->vertices[mesh_beast->num_vertices+1].block_type = chunk->blocks[x][z][y];
                            mesh_beast->vertices[mesh_beast->num_vertices+2].block_type = chunk->blocks[x][z][y];
                            mesh_beast->vertices[mesh_beast->num_vertices+3].block_type = chunk->blocks[x][z][y];
#endif
#if 1
                            // mesh_beast->vertices[mesh_beast->num_vertices+0].uv = face_uv[UV_TOP_LEFT];
                            // mesh_beast->vertices[mesh_beast->num_vertices+1].uv = face_uv[UV_BOTTOM_LEFT];
                            // mesh_beast->vertices[mesh_beast->num_vertices+2].uv = face_uv[UV_BOTTOM_RIGHT];
                            // mesh_beast->vertices[mesh_beast->num_vertices+3].uv = face_uv[UV_TOP_RIGHT];

                            mesh_beast->vertices[mesh_beast->num_vertices+0].uv = vec2_f32{spritesheet_u, spritesheet_v+ATLAS_SPRITE_SIZE};
                            mesh_beast->vertices[mesh_beast->num_vertices+1].uv = vec2_f32{spritesheet_u, spritesheet_v}; 
                            mesh_beast->vertices[mesh_beast->num_vertices+2].uv = vec2_f32{spritesheet_u+ATLAS_SPRITE_SIZE, spritesheet_v};
                            mesh_beast->vertices[mesh_beast->num_vertices+3].uv = vec2_f32{spritesheet_u+ATLAS_SPRITE_SIZE, spritesheet_v+ATLAS_SPRITE_SIZE}; 
#endif
                            mesh_beast->indices[mesh_beast->num_indices+0] = mesh_beast->num_vertices + 0;  
                            mesh_beast->indices[mesh_beast->num_indices+1] = mesh_beast->num_vertices + 1; 
                            mesh_beast->indices[mesh_beast->num_indices+2] = mesh_beast->num_vertices + 2;
                            mesh_beast->indices[mesh_beast->num_indices+3] = mesh_beast->num_vertices + 2;
                            mesh_beast->indices[mesh_beast->num_indices+4] = mesh_beast->num_vertices + 3;
                            mesh_beast->indices[mesh_beast->num_indices+5] = mesh_beast->num_vertices + 0;

                            mesh_beast->num_vertices+=4;
                            mesh_beast->num_indices+=6;
                           // add assertsss 

                        } // big if
                    } // for face loop

                } // if block type != air 

            } // FOR
        } // FOR
    } // FOR xzy

    // passthrough return.
    chunk_mesh_data data = {0};

    data.vertices = mesh_beast->vertices;
    data.indices = mesh_beast->indices;
    data.num_vertices = mesh_beast->num_vertices;
    data.num_indices = mesh_beast->num_indices;

    return data;
}


// as a return.
struct ChunkMeshData
{
    float32* vertices;
    uint64_t vertices_count;
};

struct ChunkMesher
{
    float32* buffer_of_floats;
    uint64_t size_in_floats;
    uint64_t capacity_in_floats;

    uint64_t minimum_mem_treshold; // min of mem that caller needs to provide.
                                   // I dunno if it's a good idea btw XD
};

bool_u32 chunk_mesher_init(ChunkMesher* chunk_mesher, void* memory, uint64_t memory_size)
{
    assert(memory);
    assert(chunk_mesher);

    chunk_mesher->minimum_mem_treshold = CHUNK_MESHER_MINIMUM_MEM_TRESHOLD;

    if (memory_size < chunk_mesher->minimum_mem_treshold)
    {
        return (0);
    }

    chunk_mesher->buffer_of_floats = (float32*)memory;
    chunk_mesher->capacity_in_floats = memory_size / sizeof(float32);
    chunk_mesher->size_in_floats = 0; 

    return (1);
}

ChunkMeshData create_mesh_from_chunk(ChunkMesher* chunk_mesher, Chunk* chunk)
{
    assert(chunk);
    assert(chunk_mesher);

    // reset!
    chunk_mesher->size_in_floats = 0;

    for (int x = 0; x < CHUNK_X; x++)
    {
        for (int z = 0; z < CHUNK_Z; z++)
        {
            for (int y = 0; y < CHUNK_Y; y++)
            {
#if 0
                fprintf(stderr, "[X: %d, Y: %d, Z: %d]\n", x, y, z);
#endif
                if (chunk->blocks[x][z][y] != BLOCK_TYPE_AIR)
                {
                    float32 cube_center_x = (float32)x - (CHUNK_X / 2.0f) + 0.5f;
                    float32 cube_center_z = (float32)z - (CHUNK_Z / 2.0f) + 0.5f;
                    float32 cube_center_y = (float32)y - (CHUNK_Y / 2.0f) + 0.5f;
#if 0
                    elog_f(cube_center_x);
                    elog_f(cube_center_z);
                    elog_f(cube_center_y);
#endif
                    vec3_f32 block_vertices[8]; 

                    block_vertices[0] = vec3_f32{cube_center_x-0.5f, cube_center_y-0.5f, cube_center_z-0.5f}; 
                    block_vertices[1] = vec3_f32{cube_center_x-0.5f, cube_center_y-0.5f, cube_center_z+0.5f};
                    block_vertices[2] = vec3_f32{cube_center_x-0.5f, cube_center_y+0.5f, cube_center_z-0.5f};
                    block_vertices[3] = vec3_f32{cube_center_x-0.5f, cube_center_y+0.5f, cube_center_z+0.5f};

                    block_vertices[4] = vec3_f32{cube_center_x+0.5f, cube_center_y-0.5f, cube_center_z-0.5f};
                    block_vertices[5] = vec3_f32{cube_center_x+0.5f, cube_center_y-0.5f, cube_center_z+0.5f};
                    block_vertices[6] = vec3_f32{cube_center_x+0.5f, cube_center_y+0.5f, cube_center_z-0.5f};
                    block_vertices[7] = vec3_f32{cube_center_x+0.5f, cube_center_y+0.5f, cube_center_z+0.5f};

#if 0
                    for (int i = 0; i < 8; i++)
                    {
                        vec3_f32_debug_print(block_vertices[i]);
                    }
#endif
                    // Check each neighboring block
                    for (int side = 0; side < BLOCK_SIDE_COUNT; side++)
                    {
                        vec3_i32 neighbour = vec3_i32_add(vec3_i32{x, y, z}, g_lookup_block_offsets[side]);


                        // if out of chunk boundries or there is no block.
                        // (if viable for a face creation)
                        if (neighbour.x < 0 || neighbour.x >= CHUNK_X ||
                            neighbour.z < 0 || neighbour.z >= CHUNK_Z ||
                            neighbour.y < 0 || neighbour.y >= CHUNK_Y ||
                            chunk->blocks[neighbour.x][neighbour.z][neighbour.y] == BLOCK_TYPE_AIR)
                        {
                            // add two triangles for a face
                            // NOTE(eter): Beware of y/z flip here !!!
                            switch (side)
                            {
                                case BLOCK_SIDE_X_MINUS:
                                {
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+0] = block_vertices[2].x;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+1] = block_vertices[2].y;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+2] = block_vertices[2].z;

                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+3] = block_vertices[0].x;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+4] = block_vertices[0].y;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+5] = block_vertices[0].z;

                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+6] = block_vertices[1].x;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+7] = block_vertices[1].y;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+8] = block_vertices[1].z;

                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+9] = block_vertices[1].x;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+10] = block_vertices[1].y;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+11] = block_vertices[1].z;

                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+12] = block_vertices[3].x;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+13] = block_vertices[3].y;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+14] = block_vertices[3].z;

                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+15] = block_vertices[2].x;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+16] = block_vertices[2].y;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+17] = block_vertices[2].z;
                                } break;
                                case BLOCK_SIDE_X_PLUS:
                                {
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+0] = block_vertices[7].x;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+1] = block_vertices[7].y;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+2] = block_vertices[7].z;

                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+3] = block_vertices[5].x;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+4] = block_vertices[5].y;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+5] = block_vertices[5].z;

                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+6] = block_vertices[4].x;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+7] = block_vertices[4].y;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+8] = block_vertices[4].z;

                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+9] = block_vertices[4].x;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+10] = block_vertices[4].y;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+11] = block_vertices[4].z;

                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+12] = block_vertices[6].x;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+13] = block_vertices[6].y;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+14] = block_vertices[6].z;

                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+15] = block_vertices[7].x;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+16] = block_vertices[7].y;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+17] = block_vertices[7].z;
                                } break;
                                case BLOCK_SIDE_Z_MINUS:
                                {
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+0] = block_vertices[6].x;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+1] = block_vertices[6].y;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+2] = block_vertices[6].z;

                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+3] = block_vertices[4].x;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+4] = block_vertices[4].y;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+5] = block_vertices[4].z;

                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+6] = block_vertices[0].x;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+7] = block_vertices[0].y;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+8] = block_vertices[0].z;

                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+9] = block_vertices[0].x;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+10] = block_vertices[0].y;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+11] = block_vertices[0].z;

                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+12] = block_vertices[2].x;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+13] = block_vertices[2].y;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+14] = block_vertices[2].z;

                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+15] = block_vertices[6].x;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+16] = block_vertices[6].y;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+17] = block_vertices[6].z;
                                } break;
                                case BLOCK_SIDE_Z_PLUS:
                                {
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+0] = block_vertices[3].x;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+1] = block_vertices[3].y;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+2] = block_vertices[3].z;

                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+3] = block_vertices[1].x;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+4] = block_vertices[1].y;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+5] = block_vertices[1].z;

                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+6] = block_vertices[5].x;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+7] = block_vertices[5].y;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+8] = block_vertices[5].z;

                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+9] = block_vertices[5].x;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+10] = block_vertices[5].y;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+11] = block_vertices[5].z;

                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+12] = block_vertices[7].x;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+13] = block_vertices[7].y;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+14] = block_vertices[7].z;

                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+15] = block_vertices[3].x;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+16] = block_vertices[3].y;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+17] = block_vertices[3].z;
                                } break;
                                case BLOCK_SIDE_Y_MINUS:
                                {
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+0] = block_vertices[4].x;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+1] = block_vertices[4].y;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+2] = block_vertices[4].z;

                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+3] = block_vertices[5].x;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+4] = block_vertices[5].y;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+5] = block_vertices[5].z;

                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+6] = block_vertices[1].x;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+7] = block_vertices[1].y;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+8] = block_vertices[1].z;

                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+9] = block_vertices[1].x;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+10] = block_vertices[1].y;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+11] = block_vertices[1].z;

                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+12] = block_vertices[0].x;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+13] = block_vertices[0].y;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+14] = block_vertices[0].z;

                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+15] = block_vertices[4].x;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+16] = block_vertices[4].y;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+17] = block_vertices[4].z;
                                } break;
                                case BLOCK_SIDE_Y_PLUS:
                                {
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+0] = block_vertices[2].x;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+1] = block_vertices[2].y;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+2] = block_vertices[2].z;

                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+3] = block_vertices[3].x;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+4] = block_vertices[3].y;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+5] = block_vertices[3].z;

                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+6] = block_vertices[7].x;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+7] = block_vertices[7].y;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+8] = block_vertices[7].z;

                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+9] = block_vertices[7].x;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+10] = block_vertices[7].y;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+11] = block_vertices[7].z;

                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+12] = block_vertices[6].x;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+13] = block_vertices[6].y;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+14] = block_vertices[6].z;

                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+15] = block_vertices[2].x;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+16] = block_vertices[2].y;
                                    chunk_mesher->buffer_of_floats[chunk_mesher->size_in_floats+17] = block_vertices[2].z;
                                } break;
                                default: {
                                    UNREACHABLE();
                                } break;
                            } // switch

                            chunk_mesher->size_in_floats+=18;
                            PERMA_ASSERT(chunk_mesher->size_in_floats <= MAX_POSSIBLE_FLOATS_PER_CHUNK);

                        } // big if
                    } // for face loop

                } // if block type != air 

            } // FOR
        } // FOR
    } // FOR xzy

    ChunkMeshData data = {0};
    data.vertices = chunk_mesher->buffer_of_floats;
    data.vertices_count = chunk_mesher->size_in_floats;

    return data;

} // end create_mesh...