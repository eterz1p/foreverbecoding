#include "base/base_raw.h"
#include "base/base_types.h"
#include "base/base_memory.h"
#include "base/base_random.h"
#include "base/base_math.h"

#include <assert.h>
#include <math.h>

#include "elog.h"

// defaults
#define MAX_HARDCODED_CHUNK_NUMER (256)
#define SEED_DEFAULT (1337)
#define VIEWING_DISTANCE_DEFAULT (7) // 7
#define PLAYER_AABB_Y (1.8f)
#define PLAYER_AABB_XZ (0.8f)
#define OBJECT_MAX (64)

#define DEFAULT_SAVE_FOLDER_NAME ("saves")

#define MAX_NEARBY_CHUNKS_FOR_DIST(dist) ((2 * (dist) + 1) * (2 * (dist) + 1))

// The general pattern:
// >> 1 = divide by 2
// >> 2 = divide by 4
// >> 3 = divide by 8
// >> n = divide by 2ⁿ
// Similarly, shifting left multiplies:
// << 1 = multiply by 2
// << 2 = multiply by 4
// << n = multiply by 2ⁿ

#define INVALID_OBJECT_ID (0)
internal uint64_t get_next_id(void)
{
    local_persist uint64_t id = 1;
    PERMA_ASSERT(id!=0); // rollover (paranoia)
    return id++;
}

internal inline WorldGridPos get_world_grid_pos_from_3d_pos(float32 x, float32 z)
{
    WorldGridPos world_grid_pos;
    world_grid_pos.x = floorf(x / CHUNK_X);
    world_grid_pos.z = floorf(z / CHUNK_Z);
    return world_grid_pos;
}

internal inline vec3_f32 chunk_coord_to_chunk_center_in_world_pos(WorldGridPos world_grid_pos)
{
    vec3_f32 world_chunk_center = {0};

    world_chunk_center.x = (float32)world_grid_pos.x * (float32)CHUNK_X + (float32)(CHUNK_X / 2);  
    world_chunk_center.y = (float32)(CHUNK_Y / 2);
    world_chunk_center.z = (float32)world_grid_pos.z * (float32)CHUNK_Z + (float32)(CHUNK_Z / 2); 

    return world_chunk_center;
}

struct surrounding_world_grid_positions
{
    WorldGridPos* positions;
    uint64_t count;
};

surrounding_world_grid_positions
get_surrounding_world_grid_positions(float32 x, float32 z, uint32_t distance, ScratchBuffer* transient_memory)
{
    assert(transient_memory);

    surrounding_world_grid_positions surrounding = {0};

    uint32_t num_of_nearby_chunks = (uint32_t)MAX_NEARBY_CHUNKS_FOR_DIST(distance);
    uint64_t mem_required_for_surrounding = num_of_nearby_chunks * sizeof(WorldGridPos);

    surrounding.count = num_of_nearby_chunks;
    surrounding.positions = (WorldGridPos*)scratch_buffer_bump(transient_memory, mem_required_for_surrounding);
    assert(surrounding.positions);

    // now fill up this memory with approproate thing
    WorldGridPos center = get_world_grid_pos_from_3d_pos(x, z);

    // ofsset to top left corner in world grid space
    center.x -= distance;
    center.z -= distance;

    int32_t square_side_length = (int32_t)(2 * distance + 1);

    for (int z_loop = 0; z_loop < square_side_length; z_loop++)
    {
        for (int x_loop = 0; x_loop < square_side_length; x_loop++)
        {
            // remember this trick 2D to 1D
            surrounding.positions[z_loop * square_side_length + x_loop].x = center.x + x_loop;
            surrounding.positions[z_loop * square_side_length + x_loop].z = center.z + z_loop;
        }
    }

    return surrounding;
}

// TOFUCKINDDO(eter): :D
// with force
// total_force = gravity + wind + jump_force + ...
// acceleration = total_force / mass
// velocity += acceleration
// position += velocity

// without force
// acceleration = input
// velocity += acceleration
// position += velocity

// Mass is the exception — it's a scalar (just a number),
// which is why acceleration = force / mass works: you're dividing a vector by a scalar,
// scaling it down.

struct Camera2D
{
    vec2_f32 pos;
    float32 zoom;
};

struct CameraOrientation
{
    float32 yaw; // azimuth (left/right)
    float32 pitch; // polar (up/down)
};

struct FlyCamera
{
    vec3_f32 pos;
    vec3_f32 vel;
    CameraOrientation orientation;
};

struct Player
{
    vec3_f32 pos;
    vec3_f32 vel;
    CameraOrientation orientation;
};

struct object
{
    transform transform;
    uint32_t gpu_mesh;
    bool_u32 visible;
    uint64_t id;
};

struct ChunkManager
{
    Chunk* cpu_buffer;
    GPUIndexedBuffer gpu_buffer;
    uint32_t slot_size_gpu;
    uint32_t* indices_per_chunk_counts;

    bool_u32* slots;

    uint32_t slots_max;
    uint32_t slots_active; // iter everything based on slots_active;
};

bool_u32 initialize_chunk_manager(ChunkManager* manager, Chunk* cpu_buffer, GPUIndexedBuffer gpu_buffer,
    uint32_t* indices_per_chunk_counts, uint32_t slot_size_gpu, bool_u32* slots, uint32_t slots_max)
{
    assert(manager);
    assert(cpu_buffer);
    assert(slots);
    assert(indices_per_chunk_counts);

    manager->cpu_buffer = cpu_buffer;
    manager->gpu_buffer = gpu_buffer;
    manager->indices_per_chunk_counts = indices_per_chunk_counts;
    manager->slots = slots;
    manager->slot_size_gpu = slot_size_gpu;
    manager->slots_max = slots_max;
    manager->slots_active = 0;

    return (1);
}

inline bool_u32 chunk_manager_set_slots_active(ChunkManager* manager, uint32_t new_slots_active)
{
    assert(manager);
    if (new_slots_active <= manager->slots_max)
    {
        manager->slots_active = new_slots_active;
        return (1);
    }
    return (0);
}

// struct ChunksRenderData
// {
//     GPUIndexedBuffer gpu_buffer;
//     uint32_t num_of_chunks;
//     // NOTE: maybe a better to compute transforms on the shader side?
//     mat4x4_f32* transforms;
//     uint32_t* indices_count;
// };

ChunksRenderData chunk_manager_build_render_data(ChunkManager* manager, ScratchBuffer* transient)
{
    assert(manager);
    ChunksRenderData render_data;

    render_data.gpu_buffer = manager->gpu_buffer;
    render_data.num_of_chunks = manager->slots_active;
    render_data.indices_count = manager->indices_per_chunk_counts;
    render_data.slot_size_gpu = manager->slot_size_gpu;

    // compute mesh transforms
    mat4x4_f32* transforms = (mat4x4_f32*)scratch_buffer_bump(transient,
        manager->slots_active*sizeof(mat4x4_f32));
    assert(transforms);

    for (int i = 0; i < manager->slots_active; i++)
    {
        Chunk* chunk = (manager->cpu_buffer + i);
        vec3_f32 chunk_world_pos = chunk_coord_to_chunk_center_in_world_pos(chunk->world_grid_pos);
        mat4x4_f32* m = (transforms + i);
        mat4x4_f32_identity(m);
        mat4x4_f32_set_translate(m, chunk_world_pos);
    }

    render_data.transforms = transforms;

    return (render_data);
}

struct GameContext
{
    ScratchBuffer permanent;
    ScratchBuffer transient;

    GPUTexture spritesheet;

    Camera2D overlay_camera;

    uint32_t viewing_distance;
    Player player;

    object objects[OBJECT_MAX]; 
    uint32_t object_count;

    ChunkManager chunk_manager;
    ChunkGenerator chunk_generator;
    meshbeast mesh_beast;

}; global_variable GameContext* g_gamecontext;

internal inline void game_set_player_pos(Player* player, vec3_f32 pos)
{
    assert(player);
    player->pos = pos;
}

internal uint64_t game_create_object(GameContext* game, transform* transform, uint32_t gpu_mesh)
{
    assert(game);
    assert(transform);

    uint64_t new_id = INVALID_OBJECT_ID;
    // check if not full etc etc.
    if (game->object_count >= OBJECT_MAX)
    {
        return new_id;
    }    

    new_id = get_next_id();    

    game->objects[game->object_count].id = new_id;
    game->objects[game->object_count].transform = *transform;
    game->objects[game->object_count].gpu_mesh = gpu_mesh;
    game->objects[game->object_count].visible = 1;
    
    game->object_count++;

    return new_id;
}

global_variable bool_u32 chunks_not_yet_generated = 1;

bool_u32 game_loop(GameContext* game,
                   EterContext* engine,
                   RenderContext* renderer,
                   Input* input,
                   float32 delta_time)
{
    Player* player = &g_gamecontext->player;
    Camera2D* overlay_camera = &g_gamecontext->overlay_camera;
    scratch_buffer_reset(&g_gamecontext->transient);

    if (chunks_not_yet_generated)
    {
        // TODO: here create save folderrrr.
        // create save folder if it does not exist.
        b_str8_debug_print(engine->absolute_exe_path);
        // chop off executable name.
        base_str8 here = b_str8_chop_off_including(engine->absolute_exe_path, '\\', &game->transient);
        b_str8_debug_print(here);
        
        vec3_f32 default_player_pos = {0.0f, 0.0f, 0.0f};
        game_set_player_pos(player, default_player_pos);

        surrounding_world_grid_positions surrounding = {0};
        surrounding = get_surrounding_world_grid_positions(player->pos.x,
                                                           player->pos.z,
                                                           game->viewing_distance,
                                                           &game->transient);

        elog("GENERATING CHUNKS...");
        ChunkManager* chunk_mng = &game->chunk_manager; 
        ChunkGenerator* chunk_gen = &game->chunk_generator;
        for (int i = 0; i < chunk_mng->slots_active; i++)
        {
            // OLD WAYS -> Chunk* chunk = (Chunk*)(U8_PTR(chunk_mng->cpu_buffer) + (i * chunk_mng->slot_size_cpu));
            Chunk* chunk = chunk_mng->cpu_buffer + i;
            WorldGridPos world_grid_pos = *(surrounding.positions+i);
            assert(chunk_generate_at(chunk_gen, chunk, world_grid_pos));
        } 

        meshbeast* chunk_mesher = &game->mesh_beast;

        GPUIndexedBuffer* gpu_buffer = &chunk_mng->gpu_buffer;
        uint32_t* indices_per_chunk = chunk_mng->indices_per_chunk_counts; 
        
        for (int i = 0; i < chunk_mng->slots_active; i++)
        {
            Chunk* chunk = (chunk_mng->cpu_buffer + i);
            chunk_mesh_data mesh_data = meshbeast_create_mesh_from_chunk(chunk_mesher, chunk); 

            uint64_t vertices_size = mesh_data.num_vertices*sizeof(Vertex);
            uint64_t indices_size = mesh_data.num_indices*sizeof(uint32_t);

            assert(vertices_size <= chunk_mng->slot_size_gpu);
            assert(indices_size <= chunk_mng->slot_size_gpu);

            *(indices_per_chunk + i) = mesh_data.num_indices;
            uint64_t offset_into_buffer = i * chunk_mng->slot_size_gpu; 

            assert(renderer_send_data_to_chunk_gpu_indexed_buffer_vbo(gpu_buffer,
                (void*)mesh_data.vertices, vertices_size, offset_into_buffer));
            
            assert(renderer_send_data_to_chunk_gpu_indexed_buffer_ebo(gpu_buffer,
                (void*)mesh_data.indices, indices_size, offset_into_buffer));
        }

        elog("FINITO");
        chunks_not_yet_generated = 0;
    }

    if (input->keyboard_buttons_pressed[eKEYBOARD_SPACE])
    {
        return (0);
    }

    local_persist float32 setting_mouse_sens = 0.2f;
    player->orientation.yaw += input->mouse_dx * setting_mouse_sens;
    player->orientation.pitch += -(input->mouse_dy * setting_mouse_sens);
                                // note the flip.

    if (player->orientation.pitch > 89.0f)
    {
        player->orientation.pitch = 89.0f;
    }
    else if (player->orientation.pitch < -89.0f)
    {
        player->orientation.pitch = -89.0f;
    }

    vec3_f32 world_up = {0.0f, 1.0f, 0.0f};
    vec3_f32 movement = {0.0f, 0.0f, 0.0f};
    vec3_f32 dir = direction_vector_from_spherical_coordinates(player->orientation.yaw,
                                                               player->orientation.pitch);
    
    if (input->keyboard_buttons_held[eKEYBOARD_W])
    {
        movement = vec3_f32_add(movement, dir);
    }
    if (input->keyboard_buttons_held[eKEYBOARD_S])
    {
        movement = vec3_f32_sub(movement, dir);
    }
    if (input->keyboard_buttons_held[eKEYBOARD_A] ||
        input->keyboard_buttons_held[eKEYBOARD_D])
    {
        vec3_f32 right = vec3_f32_cross(dir, world_up);
        right = vec3_f32_norm(right);
        if (input->keyboard_buttons_held[eKEYBOARD_A])
        {
            right.x = -right.x;
            right.y = -right.y;
            right.z = -right.z;
        }
        movement = vec3_f32_add(movement, right);
    }
    
    if (vec3_f32_len(movement) > 0.0f)
    {
        movement = vec3_f32_norm(movement);
        movement = vec3_f32_scale(movement,0.2f);
        player->pos = vec3_f32_add(player->pos, movement);
    }

//#define PLAYER_AABB_Y (1.8f)
//#define PLAYER_AABB_XZ (0.8f)

    vec3_f32 p_min = {(player->pos.x - (PLAYER_AABB_XZ / 2)),
                       player->pos.y,
                      (player->pos.z - (PLAYER_AABB_XZ / 2))};

    vec3_f32 p_max = {(player->pos.x + (PLAYER_AABB_XZ / 2)),
                      (player->pos.y + PLAYER_AABB_Y),
                      (player->pos.z + (PLAYER_AABB_XZ / 2))};

    aabb player_aabb = aabb_create(p_min, p_max);
    //elog("[player's aabb]");
    //vec3_f32_debug_print(player_aabb.p_min);
    //vec3_f32_debug_print(player_aabb.p_max);

    vec3_f32 pmin = {-0.5f, -0.5f, -0.5f};
    vec3_f32 pmax = {0.5f, 0.5f, 0.5f};
    aabb box = aabb_create(pmin, pmax);
    vec3_f32 origin = {0.0f, 0.0f, 0.0f};

    //game->objects[0].transform.rotation.yaw+=0.004f;
    for (int i = 0; i < OBJECT_MAX; i++)
    {
        if (game->objects[i].id != INVALID_OBJECT_ID && game->objects[i].visible)
        {
            RenderCommand command;

            mat4x4_f32 model = {0};
            transform_to_model_matrix(&model, &game->objects[i].transform);

            command.gpu_mesh = game->objects[i].gpu_mesh;
            command.model = model;

            assert(register_render_command(renderer, &command, RENDER_GROUP_DEFAULT));
        }
    }

    vec3_f32 ori = {0};
    renderer_debug_draw_anchor_at_world_center(renderer, ori);


// bool_u32 renderer_2d_set_target(Renderer2D* renderer_2d, Framebuffer* target)
// bool_u32 renderer_2d_submit_quad(Renderer2D* renderer_2d,
//                                  float32 x, float32 y, float32 w, float32 h)
// void renderer_2d_move_data_to_gpu(Renderer2D* renderer_2d)
// bool_u32 renderer_2d_move_data_to_gpu(Renderer2D* renderer_2d)
    
    assert(renderer_2d_set_target(&renderer->renderer_2d, &renderer->ui_target));
    assert(renderer_2d_submit_quad(&renderer->renderer_2d, 0.0f, 0.0f, 0.5f, 0.5f));
    assert(renderer_2d_move_data_to_gpu(&renderer->renderer_2d));

    ChunksRenderData chunk_render_data = chunk_manager_build_render_data(&game->chunk_manager,
                                                                         &game->transient);

    // 3d camera extract
    mat4x4_f32 view;
    mat4x4_f32 projection;
    create_view_matrix(&view, player->orientation.yaw, player->orientation.pitch, player->pos);
    mat4x4_f32_create_perspective_projection(&projection,
                                            90.0f,
                                            (float32)renderer->target.width/renderer->target.height,
                                            0.1f, 1000.0f);

    // 2d camera extract
    mat4x4_f32 view_2d = {0};
    mat4x4_f32 projection_2d = {0};
    create_2d_view_matrix(&view_2d, overlay_camera->pos, overlay_camera->zoom);
    float32 half_w = renderer->target.width / 2.0f;
    float32 half_h = renderer->target.height / 2.0f;
    mat4x4_f32_create_orthographic_projection(&projection_2d,
                                            -half_h, // bottom
                                            half_h,  // top
                                            -half_w, // left
                                            half_w,  // right
                                            -1.0f, 1.0f);

#if 0 
    render_settings settings = renderer_get_render_settings(renderer);
    elog_u(settings.render_width);
    elog_u(settings.render_height);
    elog_u(settings.window_width);
    elog_u(settings.window_height);
#endif
    renderer_flush(renderer,
                &view, &projection,
                &view_2d, &projection_2d,
                chunk_render_data,
                game->spritesheet);
    
    return (1);
}

////////////////////
// [NOTE TO SELF] ///////////////////
// Memory is given by the platform.///////////////
// The game manages this memory per module/system.
// If the platform memory allocation succeeds,
// then nothing in my game can really fail.
// I manage the systems, so even if something fails to init/stops functiong,
// I can still recover, as I design the system around this thought.
// eter 5.10.2026 -> 17:54:30

// TODO(eter): http://www.catb.org/esr/structure-packing/

bool_u32 game_init(MemoryBlock* memory)
{
    if (!memory)
    {
        return (0);
    }

    // TODO(eter): PLS MAKE IT SIMPLER.
    {
        assert(sizeof(GameContext) < memory->permanent_size);
        GameContext* ctx = (GameContext*)memory->permanent_memory;
        g_gamecontext = ctx;
        MEMZERO_PTR(g_gamecontext);

        // bump up memory manually like a caveman.
        uint8_t* base = (uint8_t*)memory->permanent_memory;
        uint64_t offset = sizeof(GameContext);

        assert(scratch_buffer_init(&g_gamecontext->permanent,
                                    memory->permanent_size - offset,
                                    (void*)(base+offset)));

        assert(scratch_buffer_init(&g_gamecontext->transient,
                                    memory->transient_size,
                                    memory->transient_memory));
    }

    // ASSETS XD
    {
        LoadedImage spritesheet = engine_load_image_from_path("etersheet.png");
        assert(spritesheet.pixels);
        g_gamecontext->spritesheet = renderer_create_texture(spritesheet); 
        assert(g_gamecontext->spritesheet.id != 0);
        engine_free_image(&spritesheet);
    }

    { // MESHBEAST
        uint64_t meshbeast_memory_size = MiB(64);
        void* meshbeast_memory = (void*)scratch_buffer_bump(&g_gamecontext->permanent,
                                                             meshbeast_memory_size); 
        assert(meshbeast_init(&g_gamecontext->mesh_beast, meshbeast_memory, meshbeast_memory_size));
    }

    // TODO(eter): make it dynamic somehow, now hardcoded.
    g_gamecontext->viewing_distance = VIEWING_DISTANCE_DEFAULT;
    uint32_t num_of_nearby_chunks = MAX_NEARBY_CHUNKS_FOR_DIST(g_gamecontext->viewing_distance);
    assert(num_of_nearby_chunks <= MAX_HARDCODED_CHUNK_NUMER);

#if 1 /* NEW */
    {   
        uint32_t slots_max = MAX_HARDCODED_CHUNK_NUMER;

        // NOTE(eter): gpu is 512mb per vbo/ebo but it's treated here as "one".
        uint64_t gpu_chunk_buffer_total_size = MiB(512); 
        uint64_t vbo_size = gpu_chunk_buffer_total_size;
        uint64_t ebo_size = gpu_chunk_buffer_total_size;
        uint32_t gpu_chunk_buffer_slot_size = MiB(2);
        uint32_t max_chunks_in_gpu_buffer = gpu_chunk_buffer_total_size / gpu_chunk_buffer_slot_size;
        assert(max_chunks_in_gpu_buffer == slots_max);

        bool_u32* slots = (bool_u32*)scratch_buffer_bump(&g_gamecontext->permanent,
                                        sizeof(bool_u32)*slots_max);
        assert(slots);
        
        uint32_t* indices_per_chunk_counts = (uint32_t*)scratch_buffer_bump(&g_gamecontext->permanent,
                                        sizeof(uint32_t)*slots_max);
        assert(indices_per_chunk_counts);

        Chunk* cpu_chunk_buffer = (Chunk*)scratch_buffer_bump(&g_gamecontext->permanent,
                                                            sizeof(Chunk)*slots_max);
        assert(cpu_chunk_buffer);

        GPUIndexedBuffer gpu_chunk_buffer = renderer_create_and_configure_indexed_chunk_buffer(vbo_size, ebo_size);
        assert(gpu_chunk_buffer.VAO != 0);
        assert(gpu_chunk_buffer.VBO != 0);
        assert(gpu_chunk_buffer.EBO != 0);

        ChunkManager* mng = &g_gamecontext->chunk_manager;
        assert(initialize_chunk_manager(mng, cpu_chunk_buffer, gpu_chunk_buffer, indices_per_chunk_counts,
                                        gpu_chunk_buffer_slot_size, slots, slots_max));
        assert(chunk_manager_set_slots_active(mng, num_of_nearby_chunks));
    }
#endif /* NEW */

    { // RNG
        assert(chunk_generator_initialize(&g_gamecontext->chunk_generator, SEED_DEFAULT));
    }

    g_gamecontext->overlay_camera.pos.x = 0.0f;
    g_gamecontext->overlay_camera.pos.y = 0.0f;
    g_gamecontext->overlay_camera.zoom = 1.0f;

    // NOTE(eter): for reference
    // transform t = transform_get_default();
    // t.position.x = 0.0f;
    // t.position.y = -15.0f;
    // t.position.z = -50.0f;
    // uint64_t obj_id = game_create_object(g_gamecontext, &t, R_MESH_STATIC_CHUNK);
    // assert(obj_id);

    return (1);
}