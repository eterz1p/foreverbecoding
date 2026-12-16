#include "base/base_raw.h"
#include "base/base_types.h"
#include "base/base_memory.h"
#include "base/base_str.h"

struct EterContext
{
    ScratchBuffer permanent;
    ScratchBuffer transient;
    base_str8 absolute_exe_path;
    RenderContext renderer;
}; global_variable EterContext* g_etercontext;

bool_u32 engine_init(MemoryBlock* memory)
{
    assert(g_etercontext == NULL);
    elog("[eterENGINE INFO]: Engine initialization started!");

    if (!memory)
    {
        return 0;
    }

    assert(sizeof(EterContext) < memory->permanent_size);
    EterContext* ctx = (EterContext*)memory->permanent_memory;
    g_etercontext = ctx;
    // TODO(eter): Test if virtualalloc zeros out memory.
    MEMZERO_PTR(g_etercontext);

    // bump up memory manually like a caveman.
    uint8_t* base = (uint8_t*)memory->permanent_memory;
    uint64_t offset = sizeof(EterContext);

    assert(scratch_buffer_init(&g_etercontext->permanent,
                                memory->permanent_size - offset,
                                (void*)(base+offset)));

    assert(scratch_buffer_init(&g_etercontext->transient,
                                memory->transient_size,
                                memory->transient_memory));


    base_str8 temp_path_str = sys_get_absolute_exectuable_path(&g_etercontext->permanent);
    assert(temp_path_str.mem != NULL);
    assert(temp_path_str.size > 0);
    g_etercontext->absolute_exe_path.mem = temp_path_str.mem;
    g_etercontext->absolute_exe_path.size = temp_path_str.size;

    render_settings settings;
    settings.render_width = 1920;
    settings.render_height = 1080;
    settings.window_width = 1920;
    settings.window_height = 1080;

    assert(renderer_init(&g_etercontext->renderer,
                         settings,
                         &g_etercontext->permanent,
                         &g_etercontext->transient));
    elog("[eterENGINE INFO]: Renderer initialized!");

    return 1;
}