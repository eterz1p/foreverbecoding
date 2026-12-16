#include "glad/gl.h"
#include "GLFW/glfw3.h"

#include "base/base_raw.h"
#include "base/base_types.h"
#include "elog.h"

#include <assert.h>
#include <stdio.h>

struct MemoryBlock
{
    void*     permanent_memory;
    uint64_t  permanent_size;

    void*     transient_memory;
    uint64_t  transient_size;
};

#include "eter_os.cpp"
#include "eter_renderer.cpp"
#include "eter_engine.cpp"

#include "game.cpp"

// COOL IDEA!!!
// /* If the condition is not met then exit the program with error message. */
// internal void check(_Bool condition, const char* func, int line)
// {
//     if (condition)
//         return;
//     perror(func);
//     fprintf(stderr, "%s failed in file %s at line # %d\n", func, __FILE__, line - 1);
//     exit(EXIT_FAILURE);
// }

bool_u32 glfw_allocate_memory(MemoryBlock* memory, uint64_t permanent_size, uint64_t transient_size)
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

int main(int argc, char* argv[])
{
    UNUSED(argc);
    UNUSED(argv);

    GLFWwindow* window = NULL;
    uint32_t window_width = 1280;
    uint32_t window_height = 720;
    bool_u32 running = 0;

    if (!glfwInit())
    {
        fprintf(stderr, "[FATAL]: GLFW initialization failed!");
        return 1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // TODO(eter): Check for more useful hints.

    window = glfwCreateWindow(window_width, window_height, "eter", NULL, NULL);
    if (!window)
    {
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent(window);
    gladLoadGL(glfwGetProcAddress);

    MemoryBlock engine_memory;
    MemoryBlock game_memory;

    assert(glfw_allocate_memory(&engine_memory, MiB(32), MiB(32)));
    elog("[INFO]: Engine memory allocated!");
    assert(glfw_allocate_memory(&game_memory, MiB(32), MiB(32)));
    elog("[INFO]: Game memory allocated!");

    assert(engine_init(&engine_memory));
    elog("[INFO]: Engine initialized!");
    assert(game_init(&game_memory));
    elog("[INFO]: Game initialized!");

    running = 1;
    while (running)
    {
        glfwPollEvents();
        if (glfwWindowShouldClose(window))
        {
            fprintf(stderr, "[INFO]: Bye!");
            running = 0;
        }

        render_shit(&g_etercontext->renderer);
        glfwSwapBuffers(window);
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}