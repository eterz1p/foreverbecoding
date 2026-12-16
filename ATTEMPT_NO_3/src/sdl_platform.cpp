#include <glad/gl.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <stdio.h>
#include <assert.h>

#include "base/base_raw.h"
#include "base/base_types.h"

enum
{
    eKEYBOARD_W = 0,
    eKEYBOARD_S,
    eKEYBOARD_A,
    eKEYBOARD_D,
    eKEYBOARD_SPACE,
    eKEYBOARD_COUNT
};

enum
{
    eMOUSE_LEFT = 0,
    eMOUSE_RIGHT,

    eMOUSE_COUNT,
};

// NOTE(eter): Input ideally shoudl be in eter_input and get allocated 
//             together with whole engine "module"
struct Input
{
    bool_u32 keyboard_buttons_held[eKEYBOARD_COUNT];
    bool_u32 keyboard_buttons_pressed[eKEYBOARD_COUNT];
    bool_u32 mouse_buttons_pressed[eMOUSE_COUNT];
    float32 mouse_x;
    float32 mouse_y;
    float32 mouse_dx;
    float32 mouse_dy;
};

//MEMZERO(input);

struct MemoryBlock
{
    void*     permanent_memory;
    uint64_t  permanent_size;

    void*     transient_memory;
    uint64_t  transient_size;
};


#include "eter_os.cpp"
#include "eter_asset.cpp"
#include "eter_3d.cpp"
#include "eter_renderer.cpp"
#include "eter_engine.cpp"

#include "game_chunk.cpp"
#include "game_chunk_mesher.cpp"
#include "game.cpp"

#include "elog.h"

internal void sdl_wipe_input_besides_buttons_held(Input* input)
{
    assert(input);
    uint64_t size_of_buttons_held = sizeof(*input->keyboard_buttons_held)*eKEYBOARD_COUNT;
    memset((uint8_t*)(input)+size_of_buttons_held, 0, sizeof(Input) - size_of_buttons_held);
    assert(size_of_buttons_held == sizeof(bool_u32)*eKEYBOARD_COUNT);
}

bool_u32 sdl_allocate_memory(MemoryBlock* memory, uint64_t permanent_size, uint64_t transient_size)
{
    if (memory == NULL)
    {
        return 0;
    }

    void* mem = os_allocate_memory(permanent_size + transient_size);
    // TODO(eter): os specific warnings here probably.
    if (!mem)
    {
        return 0;
    }

    memory->permanent_memory = mem;
    memory->permanent_size = permanent_size;

    // MACRO CANDIDATE.
    uint8_t* base = (uint8_t*)mem;
    uint8_t* mem_transient = base + permanent_size;

    memory->transient_memory = (void*)mem_transient;
    memory->transient_size = transient_size;

    return 1; 
}

// The default strategy I use with any bug is to:
// Try to find a way of reliably reproducing the bug so that I can
// break into the debugger when the bug happens and
// step through the code line by line to
// see how what it is doing differs from what I think it should be doing.
 
int main(int argc, char* argv[])
{
    UNUSED(argc);
    UNUSED(argv);

#if 0
#endif

    SDL_Window* window = NULL; 
    SDL_GLContext gl_context = NULL;
    uint32_t window_width = 1920; 
    uint32_t window_height = 1080; 
    bool_u32 running = 0;

    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        fprintf(stderr, "[FATAL]: SDL initialization failed: %s\n", SDL_GetError());
        return 1;
    }

    // TODO(etersai): READ SDL'S OPENGL IMPL.
    // Context version and profile
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK,  SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 6);
    // Debug context during development
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_DEBUG_FLAG);
    // Framebuffer
    SDL_GL_SetAttribute(SDL_GL_RED_SIZE,     8);
    SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE,   8);
    SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE,    8);
    SDL_GL_SetAttribute(SDL_GL_ALPHA_SIZE,   8);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE,  24);
    SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 8);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    // 4x MSAA (optional)
    SDL_GL_SetAttribute(SDL_GL_MULTISAMPLEBUFFERS,  1);
    SDL_GL_SetAttribute(SDL_GL_MULTISAMPLESAMPLES,  4);
    // this for rendering. glEnable(GL_MULTISAMPLE);

    window = SDL_CreateWindow("eter",
                              window_width, window_height,
                              SDL_WINDOW_OPENGL);
    if (!window)
    {
        fprintf(stderr, "[FATAL]: Could not create window: %s\n", SDL_GetError());
        return 1;
    }

    gl_context = SDL_GL_CreateContext(window);
    if (!gl_context)
    {
        fprintf(stderr, "[FATAL]: Could not create OpenGL context: %s\n", SDL_GetError());
        return 1;
    }

    // TODO resolve gl given parameters
    if (!SDL_GL_MakeCurrent(window, gl_context))
    {
        fprintf(stderr, "[FATAL]: Could not gl make current: %s\n", SDL_GetError());
    }
    if (!gladLoadGL(SDL_GL_GetProcAddress))
    {
        fprintf(stderr, "[FATAL]: Error loading opengl functions.");
        return 1;
    }

    // VSync ON
    SDL_GL_SetSwapInterval(1);
    
    MemoryBlock engine_memory = {0};
    MemoryBlock game_memory = {0};

    assert(sdl_allocate_memory(&engine_memory, MiB(32), MiB(32)));
    elog("[INFO]: Engine memory allocated!");
    assert(sdl_allocate_memory(&game_memory, MiB(256), MiB(32)));
    elog("[INFO]: Game memory allocated!");

    assert(engine_init(&engine_memory));
    elog("[INFO]: Engine initialized!");
    assert(game_init(&game_memory));
    elog("[INFO]: Game initialized!");

    Input input = {0};
    SDL_SetWindowRelativeMouseMode(window, true);

// {
//     SDL_EventType type; /**< SDL_EVENT_MOUSE_MOTION */
//     Uint32 reserved;
//     Uint64 timestamp;   /**< In nanoseconds, populated using SDL_GetTicksNS() */
//     SDL_WindowID windowID; /**< The window with mouse focus, if any */
//     SDL_MouseID which;  /**< The mouse instance id in relative mode, SDL_TOUCH_MOUSEID for touch events, or 0 */
//     SDL_MouseButtonFlags state;       /**< The current button state */
//     float x;            /**< X coordinate, relative to window */
//     float y;            /**< Y coordinate, relative to window */
//     float xrel;         /**< The relative motion in the X direction */
//     float yrel;         /**< The relative motion in the Y direction */
// } SDL_MouseMotionEvent;

// if (event.type == SDL_EVENT_MOUSE_WHEEL)
// {
//     float scroll = event.wheel.y; // positive = up
// }

    float32 delta_time = 0.0f;
    uint64_t now_tick = 0;
    uint64_t prev_tick = SDL_GetTicksNS();

    running = 1;
    while (running)
    {
        float32 mouse_x = 0.0f;
        float32 mouse_y = 0.0f;
        SDL_GetMouseState(&mouse_x, &mouse_y);
        input.mouse_x = mouse_x;
        input.mouse_y = mouse_y;
        float32 dx_total = 0.0f;
        float32 dy_total = 0.0f;
        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT) 
            {
                fprintf(stderr, "[INFO]: Bye!");
                running = 0;
            }

            // TODO(eter): READ SDL!!!
            if (event.type == SDL_EVENT_MOUSE_MOTION)
            {
                dx_total += event.motion.xrel;
                dy_total += event.motion.yrel;
            }

            if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN)
            {
                if (event.button.button == SDL_BUTTON_LEFT)
                {
                    input.mouse_buttons_pressed[eMOUSE_LEFT] = 1;
                }
                if (event.button.button == SDL_BUTTON_RIGHT)
                {
                    input.mouse_buttons_pressed[eMOUSE_RIGHT] = 1;
                }
            }
            
            if (event.type == SDL_EVENT_KEY_DOWN && event.key.repeat == 0)
            {
                switch (event.key.key)
                {
                    case SDLK_W:
                    {
                        input.keyboard_buttons_pressed[eKEYBOARD_W] = 1;
                        input.keyboard_buttons_held[eKEYBOARD_W] = 1;
                    } break;
                    case SDLK_S:
                    {
                        input.keyboard_buttons_pressed[eKEYBOARD_S] = 1;
                        input.keyboard_buttons_held[eKEYBOARD_S] = 1;
                    } break;
                    case SDLK_A:
                    {
                        input.keyboard_buttons_pressed[eKEYBOARD_A] = 1;
                        input.keyboard_buttons_held[eKEYBOARD_A] = 1;
                    } break;
                    case SDLK_D:
                    {
                        input.keyboard_buttons_pressed[eKEYBOARD_D] = 1;
                        input.keyboard_buttons_held[eKEYBOARD_D] = 1;
                    } break;
                    case SDLK_SPACE:
                    {
                        input.keyboard_buttons_pressed[eKEYBOARD_SPACE] = 1;
                        input.keyboard_buttons_held[eKEYBOARD_SPACE] = 1;
                    } break;
                }
            }

            if (event.type == SDL_EVENT_KEY_UP)
            {
                switch (event.key.key)
                {
                    case SDLK_W:
                    {
                        input.keyboard_buttons_held[eKEYBOARD_W] = 0;
                    } break;
                    case SDLK_S:
                    {
                        input.keyboard_buttons_held[eKEYBOARD_S] = 0;
                    } break;
                    case SDLK_A:
                    {
                        input.keyboard_buttons_held[eKEYBOARD_A] = 0;
                    } break;
                    case SDLK_D:
                    {
                        input.keyboard_buttons_held[eKEYBOARD_D] = 0;
                    } break;
                    case SDLK_SPACE:
                    {
                        input.keyboard_buttons_held[eKEYBOARD_SPACE] = 0;
                    } break;
                }
            } // if SDL_EVENT_KEY_UP
            
        } // while sdl_event
        input.mouse_dx = dx_total;
        input.mouse_dy = dy_total;
#if 0
        elog_f(dx_total);
        elog_f(dy_total);
#endif
#if 0
        elog_f(input.mouse_x);
        elog_f(input.mouse_y);
#endif

        if (!game_loop(g_gamecontext, g_etercontext, &g_etercontext->renderer, &input, delta_time))
        {
            elog("[!game_loop]");
            running = 0;
        }
        SDL_GL_SwapWindow(window);
        sdl_wipe_input_besides_buttons_held(&input);

        now_tick = SDL_GetTicksNS();
        delta_time = (now_tick - prev_tick) / 1000000000.0f;
        prev_tick = now_tick;
    }

    SDL_GL_DestroyContext(gl_context);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
