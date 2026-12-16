#include <glad/gl.h>

#include "base/base_raw.h"
#include "base/base_types.h"
#include "base/base_math.h"
#include "base/base_memory.h"

#include <stdio.h>
#include <assert.h>

#include "eter_embed_tileset.cpp"

// No — glDrawArrays first and count are in vertices, not bytes or floats.
// So you'd need to divide your byte offset by stride (12 bytes, 3 floats)
// to get the vertex index.

struct eColor
{
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;
};

struct render_settings
{
    uint32_t render_width;
    uint32_t render_height;
    uint32_t window_width;
    uint32_t window_height;
};

struct GPUBuffer
{
    GLuint VBO;
    GLuint VAO;
    uint64_t size;
    uint64_t capacity;
};

struct GPUIndexedBuffer
{
    GLuint VBO;
    GLuint EBO;
    GLuint VAO;

    uint64_t size_vbo;
    uint64_t size_ebo;

    uint64_t capacity_vbo;
    uint64_t capacity_ebo;
};

bool_u32 renderer_create_gpu_indexed_buffer(GPUIndexedBuffer* buffer,
                                            uint64_t capacity_vbo, uint64_t capacity_ebo)
{
    assert(buffer);
    assert(buffer->VBO == 0); 
    assert(buffer->EBO == 0);
    assert(buffer->VAO == 0);

    GLuint VBO;
    GLuint EBO;
    GLuint VAO;
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);
    glGenVertexArrays(1, &VAO);

    if (VBO == 0 || EBO == 0 || VAO == 0)
    {
        glDeleteBuffers(1, &VBO);
        glDeleteBuffers(1, &EBO);
        glDeleteVertexArrays(1, &VAO);
        return (0);
    }

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, capacity_vbo, NULL, GL_DYNAMIC_DRAW);
    if (glGetError() == GL_OUT_OF_MEMORY)
    {
        return (0);
    }

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, capacity_ebo, NULL, GL_DYNAMIC_DRAW);
    if (glGetError() == GL_OUT_OF_MEMORY)
    {
        return (0);
    }

    glBindVertexArray(0);

    buffer->VBO = VBO;
    buffer->EBO = EBO;
    buffer->VAO = VAO;
    buffer->capacity_vbo = capacity_vbo;
    buffer->capacity_ebo = capacity_ebo;
    buffer->size_vbo = 0;
    buffer->size_ebo = 0;

    return (1);
}

/* CHUNK GAME SPECIFIC GPUIndexedBuffer interactions, ignores some struct members etc...*/
#if 1
bool_u32 renderer_send_data_to_chunk_gpu_indexed_buffer_vbo(GPUIndexedBuffer* buffer,
                    void* data, uint64_t data_size, uint64_t offset_into_buffer)
{
    assert(buffer);
    assert(data);

    if (offset_into_buffer >= buffer->capacity_vbo ||    
        data_size > buffer->capacity_vbo - offset_into_buffer)    
    {
        return (0);
    }

    glBindBuffer(GL_ARRAY_BUFFER, buffer->VBO);
    glBufferSubData(GL_ARRAY_BUFFER, offset_into_buffer, data_size, data);

    GLenum err = glGetError();
    if (err != GL_NO_ERROR)
    {
        return (0);
    }

    return (1);
}

bool_u32 renderer_send_data_to_chunk_gpu_indexed_buffer_ebo(GPUIndexedBuffer* buffer,
                    void* data, uint64_t data_size, uint64_t offset_into_buffer)
{
    assert(buffer);
    assert(data);

    if (offset_into_buffer >= buffer->capacity_ebo ||    
        data_size > buffer->capacity_ebo - offset_into_buffer)    
    {
        return (0);
    }

    glBindVertexArray(buffer->VAO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, buffer->EBO);
    glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, offset_into_buffer, data_size, data);
    glBindVertexArray(0);

    GLenum err = glGetError();
    if (err != GL_NO_ERROR)
    {
        return (0);
    }

    return (1);
}
#endif /* CHUNK GAME SPECIFIC GPUIndexedBuffer interactions, ignores some struct members etc...*/

/* CORRECT GPUIndexedBuffer interaction functions. */
#if 1
void renderer_gpu_indexed_buffer_zero_out(GPUIndexedBuffer* buffer)
{
    if (buffer)
    {
        buffer->size_vbo = 0;
        buffer->size_ebo = 0;
    }
}

bool_u32 renderer_send_data_to_gpu_indexed_buffer_vbo(GPUIndexedBuffer* buffer, void* data, uint64_t data_size, uint64_t* offset)
{
    assert(buffer);
    assert(data);

    if (buffer->size_vbo + data_size > buffer->capacity_vbo)
    {
        return (0);
    }

    glBindBuffer(GL_ARRAY_BUFFER, buffer->VBO);
    glBufferSubData(GL_ARRAY_BUFFER, buffer->size_vbo, data_size, data);

    GLenum err = glGetError();
    if (err != GL_NO_ERROR)
    {
        return (0);
    }

    if (offset)
    {
        *offset = buffer->size_vbo;
    }

    buffer->size_vbo += data_size;

    return (1);
}

bool_u32 renderer_send_data_to_gpu_indexed_buffer_ebo(GPUIndexedBuffer* buffer, void* data, uint64_t data_size, uint64_t* offset)
{
    assert(buffer);
    assert(data);

    if (buffer->size_ebo + data_size > buffer->capacity_ebo)
    {
        return (0);
    }

    glBindVertexArray(buffer->VAO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, buffer->EBO);
    glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, buffer->size_ebo, data_size, data);
    glBindVertexArray(0);

    GLenum err = glGetError();
    if (err != GL_NO_ERROR)
    {
        return (0);
    }

    if (offset)
    {
        *offset = buffer->size_ebo;
    }

    buffer->size_ebo += data_size;

    return (1);
}
#endif /* CORRECT GPUIndexedBuffer interaction functions. */

bool_u32 renderer_create_gpu_buffer(GPUBuffer* buffer, uint64_t capacity)
{
    assert(buffer);
    assert(buffer->VBO == 0); 
    assert(buffer->VAO == 0);

    GLuint VBO;
    GLuint VAO;
    glGenBuffers(1, &VBO);
    glGenVertexArrays(1, &VAO);

    if (VBO == 0 || VAO == 0)
    {
        glDeleteVertexArrays(1, &VAO);
        glDeleteBuffers(1, &VBO);
        return (0);
    }

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, capacity, NULL, GL_DYNAMIC_DRAW);
    if (glGetError() == GL_OUT_OF_MEMORY)
    {
        return (0);
    }

    glBindVertexArray(0);

    buffer->VBO = VBO;
    buffer->VAO = VAO;
    buffer->size = 0;
    buffer->capacity = capacity;
    
    return (1);
}

bool_u32 renderer_send_data_to_gpu_buffer(GPUBuffer* buffer, void* data, uint64_t data_size, uint64_t* offset)
{
    assert(buffer);
    assert(data);

    if (buffer->size + data_size > buffer->capacity)
    {
        return (0);
    }

    glBindBuffer(GL_ARRAY_BUFFER, buffer->VBO);
    glBufferSubData(GL_ARRAY_BUFFER, buffer->size, data_size, data);

    if (offset)
    {
        *offset = buffer->size;
    }
    
    buffer->size += data_size;

    return (1);
}

// glGenBuffers — generates a buffer object name
// glBindBuffer(GL_ARRAY_BUFFER, ...) — binds it as a vertex buffer
// glBufferData(GL_ARRAY_BUFFER, total_size, NULL, GL_DYNAMIC_DRAW) — allocates the full
// buffer upfront on the GPU with NULL data (no upload yet).
// GL_DYNAMIC_DRAW hints to the driver that you'll be updating it frequently
// glBufferSubData(GL_ARRAY_BUFFER, offset, size, data) — uploads a chunk's mesh data
// at a specific byte offset into the already-allocated buffer

// So the pattern is: allocate once with glBufferData,
// then upload each chunk with glBufferSubData at increasing offsets.
// The total size you pass to glBufferData would be 
// num_chunks * MAX_FLOATS_PER_CHUNK * sizeof(float32) as your worst case reservation.

struct GPUMesh
{
    GLuint VAO;
    GLuint VBO;
    uint32_t vertex_count; 
};

struct GPUMeshIndexed
{
    GLuint VAO;
    GLuint VBO;
    GLuint EBO;
    uint32_t num_vertices;
    uint32_t num_indices;
};

enum
{
    R_MESH_STATIC_TRIANGLE = 0,
    R_MESH_STATIC_QUAD, 
    R_MESH_STATIC_CUBE,

    R_MESH_STATIC_COUNT,
};

// TODO(eter): this shoudl go to renderer ctx.
internal GPUMesh static_meshes[R_MESH_STATIC_COUNT];

struct GPUTexture
{
    GLuint id;
    int32_t width;    
    int32_t height;    
    int32_t channels;    
};

GPUTexture renderer_create_texture(LoadedImage image)
{
    assert(image.pixels != NULL);
    assert(image.width >= 0);
    assert(image.channels == 4);

    GLuint texture;
    glGenTextures(1, &texture);
    assert(texture != 0);

    glBindTexture(GL_TEXTURE_2D, texture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);	
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, image.width, image.height, 0, GL_RGBA, GL_UNSIGNED_BYTE, (void*)image.pixels);
    //glGenerateMipmap(GL_TEXTURE_2D);

    GPUTexture tex = {0};

    tex.id = texture;
    tex.width = image.width;
    tex.height = image.height;
    tex.channels = image.channels;

    return tex;
}

// OPENGL example on how to use indexed drawing.
// ---
// quad vertices: position (x,y,z) + color (r,g,b)
// ---
// f32 vertices[] = {
//     // pos              // color
//      0.5f,  0.5f, 0.0f,   1,0,0,   // top right
//      0.5f, -0.5f, 0.0f,   0,1,0,   // bottom right
//     -0.5f, -0.5f, 0.0f,   0,0,1,   // bottom left
//     -0.5f,  0.5f, 0.0f,   1,1,0,   // top left
// };

// // two triangles — indices reuse the four verts above
// u32 indices[] = {
//     0, 1, 3,   // triangle 1
//     1, 2, 3,   // triangle 2
// };

// // ---
// // setup
// // ---
// u32 VAO, VBO, EBO;

// glGenVertexArrays(1, &VAO);
// glGenBuffers(1, &VBO);
// glGenBuffers(1, &EBO);

// glBindVertexArray(VAO);          // record everything below into VAO

//     glBindBuffer(GL_ARRAY_BUFFER, VBO);
//     glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

//     glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
//     glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

//     // attrib 0 — position (3 floats, stride = 6 floats)
//     glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6*sizeof(f32), (void*)0);
//     glEnableVertexAttribArray(0);

//     // attrib 1 — color (3 floats, offset after the 3 position floats)
//     glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6*sizeof(f32), (void*)(3*sizeof(f32)));
//     glEnableVertexAttribArray(1);

// glBindVertexArray(0);            // done recording

// // ---
// // draw loop
// // ---
// glBindVertexArray(VAO);
// glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
// glBindVertexArray(0);

// // ---
// // cleanup
// // ---
// glDeleteVertexArrays(1, &VAO);
// glDeleteBuffers(1, &VBO);
// glDeleteBuffers(1, &EBO);

// glGenVertexArrays(1, &VAO) — generates a VAO
// glBindVertexArray(VAO) — bind it, everything you set up now gets remembered by this VAO
// glBindBuffer(GL_ARRAY_BUFFER, VBO) — bind your VBO while the VAO is bound
// glVertexAttribPointer(index, size, type, normalized, stride, offset) — tells OpenGL
// how to interpret the buffer data. For plain xyz floats:
// index=0, size=3, type=GL_FLOAT, normalized=GL_FALSE, stride=12 (3 floats * 4 bytes), offset=0
// glEnableVertexAttribArray(0) — enables the attribute at index 0
// glBindVertexArray(0) — unbind when done setting up
// Then at draw time just glBindVertexArray(VAO) and call glDrawArrays.
// The VAO remembers everything else.

internal bool_u32 renderer_create_basic_static_meshes(void)
{
    float32 triangle_vertices[] =
    {   // position
        -0.5f, -0.5f, 
         0.5f, -0.5f,
         0.0f,  0.5f,
    };  

    float32 quad_vertices[] = 
    { 
        // positions   // texCoords
        -1.0f,  1.0f,  0.0f, 1.0f,
        -1.0f, -1.0f,  0.0f, 0.0f,
         1.0f, -1.0f,  1.0f, 0.0f,

        -1.0f,  1.0f,  0.0f, 1.0f,
         1.0f, -1.0f,  1.0f, 0.0f,
         1.0f,  1.0f,  1.0f, 1.0f
    };

    float32 cube_vertices[] =
    {
        // front
        -0.5f, -0.5f,  0.5f,
         0.5f, -0.5f,  0.5f,
         0.5f,  0.5f,  0.5f,
         0.5f,  0.5f,  0.5f,
        -0.5f,  0.5f,  0.5f,
        -0.5f, -0.5f,  0.5f,
        // back
        -0.5f, -0.5f, -0.5f,
         0.5f,  0.5f, -0.5f,
         0.5f, -0.5f, -0.5f,
         0.5f,  0.5f, -0.5f,
        -0.5f, -0.5f, -0.5f,
        -0.5f,  0.5f, -0.5f,
        // left
        -0.5f, -0.5f, -0.5f,
        -0.5f, -0.5f,  0.5f,
        -0.5f,  0.5f,  0.5f,
        -0.5f,  0.5f,  0.5f,
        -0.5f,  0.5f, -0.5f,
        -0.5f, -0.5f, -0.5f,
        // right
         0.5f, -0.5f,  0.5f,
         0.5f, -0.5f, -0.5f,
         0.5f,  0.5f, -0.5f,
         0.5f,  0.5f, -0.5f,
         0.5f,  0.5f,  0.5f,
         0.5f, -0.5f,  0.5f,
        // top
        -0.5f,  0.5f,  0.5f,
         0.5f,  0.5f,  0.5f,
         0.5f,  0.5f, -0.5f,
         0.5f,  0.5f, -0.5f,
        -0.5f,  0.5f, -0.5f,
        -0.5f,  0.5f,  0.5f,
        // bottom
        -0.5f, -0.5f,  0.5f,
         0.5f, -0.5f, -0.5f,
         0.5f, -0.5f,  0.5f,
         0.5f, -0.5f, -0.5f,
        -0.5f, -0.5f,  0.5f,
        -0.5f, -0.5f, -0.5f,
    };

    {
        GLuint VAO, VBO;
        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);
        assert(VAO != 0);
        assert(VBO != 0);
        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(triangle_vertices), triangle_vertices, GL_STATIC_DRAW);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float32), (void*)0);
        glEnableVertexAttribArray(0);

        static_meshes[R_MESH_STATIC_TRIANGLE].VAO = VAO;
        static_meshes[R_MESH_STATIC_TRIANGLE].VBO = VBO;
        static_meshes[R_MESH_STATIC_TRIANGLE].vertex_count = 3;
    }

    {
        GLuint VAO, VBO;
        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);
        assert(VAO != 0);
        assert(VBO != 0);
        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(quad_vertices), quad_vertices, GL_STATIC_DRAW);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float32), (void*)0);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float32), (void*)(2*sizeof(float32)));
        glEnableVertexAttribArray(0);
        glEnableVertexAttribArray(1);

        static_meshes[R_MESH_STATIC_QUAD].VAO = VAO;
        static_meshes[R_MESH_STATIC_QUAD].VBO = VBO;
        static_meshes[R_MESH_STATIC_QUAD].vertex_count = 6;
    }

    {
        GLuint VAO, VBO;
        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);
        assert(VAO != 0);
        assert(VBO != 0);
        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(cube_vertices), cube_vertices, GL_STATIC_DRAW);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float32), (void*)0);
        glEnableVertexAttribArray(0);

        static_meshes[R_MESH_STATIC_CUBE].VAO = VAO;
        static_meshes[R_MESH_STATIC_CUBE].VBO = VBO;
        static_meshes[R_MESH_STATIC_CUBE].vertex_count = 36;
    }

    return (1);
}

// https://blog.johnnovak.net/2016/09/21/what-every-coder-should-know-about-gamma/

struct ShaderProgram
{
    GLuint id;
};

ShaderProgram create_shader_program_from_memory(const char* vertex, const char* fragment)
{
    GLint success;

    GLuint vert = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vert, 1, &vertex, NULL);
    glCompileShader(vert);

    glGetShaderiv(vert, GL_COMPILE_STATUS, &success);
    if(!success) 
    {
        char log[512];
        glGetShaderInfoLog(vert, 512, NULL, log);
        fprintf(stderr, "Vert compile error : %s\n", log);
        assert(0);
        return ShaderProgram{0};
    }

    GLuint frag = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(frag, 1, &fragment, NULL);
    glCompileShader(frag);

    glGetShaderiv(frag, GL_COMPILE_STATUS, &success);
    if(!success) 
    {
        char log[512];
        glGetShaderInfoLog(frag, 512, NULL, log);
        fprintf(stderr, "Frag compile error : %s\n", log);
        assert(0);
        return ShaderProgram{0};
    }

    GLuint program = glCreateProgram();
    glAttachShader(program, vert);
    glAttachShader(program, frag);
    glLinkProgram(program);

    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if(!success) 
    {
        char log[512];
        glGetProgramInfoLog(program, 512, NULL, log);
        fprintf(stderr, "Link error: %s\n", log);
        assert(0);
        return ShaderProgram{0};
    }

    glDeleteShader(vert);
    glDeleteShader(frag);

    return ShaderProgram{program};
}

ShaderProgram shader_program_create_from_paths(const char* vertex_path,
                                               const char* fragment_path,
                                               ScratchBuffer* transient)
{
    assert(vertex_path);
    assert(fragment_path);
    assert(transient);

    scratch_buffer_save_cursor(transient);

    char* vertex = (char*)os_read_text_file_and_null_terminate(vertex_path, transient);
    char* fragment = (char*)os_read_text_file_and_null_terminate(fragment_path, transient); 
    assert(vertex);
    assert(fragment);
    ShaderProgram prog = create_shader_program_from_memory(vertex, fragment);

    scratch_buffer_restore_cursor(transient);

    if (prog.id == 0)
    {
        assert(0);
        return ShaderProgram{0};
    }

    return prog;
}

void shader_program_set_mat4x4_f32(ShaderProgram program, mat4x4_f32* m, const char* uniform_name)
{
    assert(program.id != 0);
    assert(uniform_name);
    assert(m);
    GLint loc = glGetUniformLocation(program.id, uniform_name);
    assert(loc != -1);
    glUniformMatrix4fv(loc, 1, GL_FALSE, (float*)m->m);
}

struct Framebuffer
{
    GLuint id;
    GLuint color_texture;
    GLuint depth_n_stencil_texture;
    uint32_t width;
    uint32_t height;
};

bool_u32 gl_framebuffer_create(Framebuffer* framebuffer, uint32_t width, uint32_t height)
{
    assert(framebuffer);

    GLuint FBO;
    glGenFramebuffers(1, &FBO);
    glBindFramebuffer(GL_FRAMEBUFFER, FBO);

    // create a color attachment texture
    GLuint color;
    glGenTextures(1, &color);
    glBindTexture(GL_TEXTURE_2D, color);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, color, 0);

    // create a texture for depth and stencil attachment
    GLuint depth_n_stencil;
    glGenTextures(1, &depth_n_stencil);
    glBindTexture(GL_TEXTURE_2D, depth_n_stencil);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH24_STENCIL8, width, height, 0, GL_DEPTH_STENCIL, GL_UNSIGNED_INT_24_8, NULL);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_TEXTURE_2D, depth_n_stencil, 0);
    // now that we actually created the framebuffer and added all attachments we want to check if it is actually complete now
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glDeleteFramebuffers(1, &FBO);
        glDeleteTextures(1, &color);
        glDeleteTextures(1, &depth_n_stencil);
        return 0;
    }
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    framebuffer->id = FBO;
    framebuffer->color_texture = color;
    framebuffer->depth_n_stencil_texture = depth_n_stencil;
    framebuffer->width = width;
    framebuffer->height = height;

    return 1;
}

struct RenderCommand
{
    uint32_t gpu_mesh;
    mat4x4_f32 model;
};

enum
{
    RENDER_GROUP_DEFAULT = 0,

    RENDER_GROUP_COUNT
};

#define MAX_COMMANDS_PER_GROUP (1024)
struct RenderGroup
{
    RenderCommand commands[MAX_COMMANDS_PER_GROUP];
    uint32_t command_count;
};

#define RENDERER_2D_VERTICES_DEFAULT_MEMORY_MAX (MiB(1))
#define RENDERER_2D_INDICES_DEFAULT_MEMORY_MAX (MiB(1))

struct QuadVertex
{
    vec3_f32 pos;
    vec2_f32 uv;
};

struct Renderer2D
{
    ShaderProgram shader;
    GPUIndexedBuffer buffer;
    Framebuffer* target;
    // cpu side buffers.
    QuadVertex* vertices;
    uint16_t* indices; // <- GL_UNSIGNED_SHORT
    uint32_t capacity_vertices;
    uint32_t capacity_indices;
    uint32_t count_indices;
    uint32_t count_vertices;
};

struct RenderContext
{
    Framebuffer target;
    ShaderProgram shader_default;
    ShaderProgram shader_chunk;
    ShaderProgram shader_screen;
    RenderGroup groups[RENDER_GROUP_COUNT];

    uint32_t window_width;
    uint32_t window_height;

    Renderer2D renderer_2d;
    Framebuffer ui_target;

// NOTE(eter): Make macro out of this.
// bool_u32 buffer_created = renderer_create_gpu_buffer(&renderer->debug_geometry_buffer, MiB(1));
// assert(buffer_created);

    bool_u32 debug_initialized;
    bool_u32 debug_draw_geometry;
    ShaderProgram debug_shader;
    GPUBuffer debug_geometry_buffer;
};

internal bool_u32 renderer_initialize_2d_subsystem(Renderer2D* renderer_2d,
                                                  ScratchBuffer* permanent,
                                                  ScratchBuffer* transient)
{
    assert(renderer_2d);

    ShaderProgram program_2d = shader_program_create_from_paths("2d.vs", "2d.fs", transient);
    assert(program_2d.id != 0);
    renderer_2d->shader = program_2d;

    // NOTE(eter): if i calculated correctly 1 mib for vertices
    // shoudl be enough for around 13,000 individual quads.
    // prepare cpu side buffers.
    renderer_2d->vertices = (QuadVertex*)scratch_buffer_bump(permanent,
                                        RENDERER_2D_VERTICES_DEFAULT_MEMORY_MAX);
    assert(renderer_2d->vertices);
    renderer_2d->indices = (uint16_t*)scratch_buffer_bump(permanent,
                                        RENDERER_2D_INDICES_DEFAULT_MEMORY_MAX);
    assert(renderer_2d->indices);
    // calculate capacity based on memory available.
    uint32_t cap_vertices = (uint32_t)(RENDERER_2D_VERTICES_DEFAULT_MEMORY_MAX / sizeof(QuadVertex));
    uint32_t cap_indices = (uint32_t)(RENDERER_2D_INDICES_DEFAULT_MEMORY_MAX / sizeof(uint16_t));
    assert(cap_indices > cap_vertices); /* weak check. */

    renderer_2d->capacity_vertices = cap_vertices;
    renderer_2d->capacity_indices = cap_indices;
    renderer_2d->count_vertices = 0;
    renderer_2d->count_indices = 0;

    // prepare gpu side buffer.
    GPUIndexedBuffer gpu_buf = {0};
    assert(renderer_create_gpu_indexed_buffer(&gpu_buf,
        RENDERER_2D_VERTICES_DEFAULT_MEMORY_MAX,
        RENDERER_2D_INDICES_DEFAULT_MEMORY_MAX));

    // configure gpu side buffer for 2d rendering.
    glBindVertexArray(gpu_buf.VAO);
    glBindBuffer(GL_ARRAY_BUFFER, gpu_buf.VBO);
    // attrib 0 pos
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(QuadVertex), (void*)0);
    glEnableVertexAttribArray(0);
    // attrib 1 uv
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(QuadVertex), (void*)(3*sizeof(float32)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);

    renderer_2d->buffer = gpu_buf;
    renderer_2d->target = NULL;

    return (1);
}

bool_u32 renderer_2d_set_target(Renderer2D* renderer_2d, Framebuffer* target)
{
    if (renderer_2d != NULL)
    {
        renderer_2d->target = target;
        return (1);
    }
    return (0);
}

// struct QuadVertex
// {
//     vec3_f32 pos;
//     vec2_f32 uv;
// };

// struct Renderer2D
// {
//     ShaderProgram shader;
//     GPUIndexedBuffer buffer;
//     Framebuffer* target;
//     // cpu side buffers.
//     QuadVertex* vertices;
//     uint16_t* indices; // <- GL_UNSIGNED_SHORT
//     uint32_t capacity_vertices;
//     uint32_t capacity_indices;
//     uint32_t count_indices;
//     uint32_t count_vertices;
// };

bool_u32 renderer_2d_submit_quad(Renderer2D* renderer_2d,
                                 float32 x, float32 y, float32 w, float32 h)
{
    assert(renderer_2d);

    // NOTE: check for indices, but vertices shoudl always be first to "fill up"
    if (renderer_2d->count_vertices + 4 > renderer_2d->capacity_vertices)
    {
        return (0);
    }

    uint32_t base_vertex = renderer_2d->count_vertices;
    uint32_t base_index  = renderer_2d->count_indices;

    // Vertex 1
    renderer_2d->vertices[base_vertex + 0].pos.x = x;
    renderer_2d->vertices[base_vertex + 0].pos.y = y;
    renderer_2d->vertices[base_vertex + 0].pos.z = 0.0f;

    renderer_2d->vertices[base_vertex + 0].uv.x = 0.0f;
    renderer_2d->vertices[base_vertex + 0].uv.y = 0.0f;

    // Vertex 2
    renderer_2d->vertices[base_vertex + 1].pos.x = x;
    renderer_2d->vertices[base_vertex + 1].pos.y = y - h;
    renderer_2d->vertices[base_vertex + 1].pos.z = 0.0f;

    renderer_2d->vertices[base_vertex + 1].uv.x = 0.0f;
    renderer_2d->vertices[base_vertex + 1].uv.y = 0.0f;

    // Vertex 3
    renderer_2d->vertices[base_vertex + 2].pos.x = x + w;
    renderer_2d->vertices[base_vertex + 2].pos.y = y - h;
    renderer_2d->vertices[base_vertex + 2].pos.z = 0.0f;

    renderer_2d->vertices[base_vertex + 2].uv.x = 0.0f;
    renderer_2d->vertices[base_vertex + 2].uv.y = 0.0f;

    // Vertex 4
    renderer_2d->vertices[base_vertex + 3].pos.x = x + w;
    renderer_2d->vertices[base_vertex + 3].pos.y = y;
    renderer_2d->vertices[base_vertex + 3].pos.z = 0.0f;

    renderer_2d->vertices[base_vertex + 3].uv.x = 0.0f;
    renderer_2d->vertices[base_vertex + 3].uv.y = 0.0f;

    // indices
    renderer_2d->indices[base_index + 0] = base_vertex + 0;
    renderer_2d->indices[base_index + 1] = base_vertex + 1;
    renderer_2d->indices[base_index + 2] = base_vertex + 2;
    renderer_2d->indices[base_index + 3] = base_vertex + 2;
    renderer_2d->indices[base_index + 4] = base_vertex + 3;
    renderer_2d->indices[base_index + 5] = base_vertex + 0;

    renderer_2d->count_vertices += 4;
    renderer_2d->count_indices += 6;

    return (1);
}

bool_u32 renderer_2d_move_data_to_gpu(Renderer2D* renderer_2d)
{
    assert(renderer_2d);

    // send to gpu
    uint64_t size_vertices = renderer_2d->count_vertices*sizeof(QuadVertex);  
    uint64_t size_indices = renderer_2d->count_indices*sizeof(uint16_t); 

    bool_u32 vbo_result = renderer_send_data_to_gpu_indexed_buffer_vbo(&renderer_2d->buffer,
                                    renderer_2d->vertices, size_vertices, NULL);
    if (vbo_result == 0)
    {
        return (0);
    }
    bool_u32 ebo_result = renderer_send_data_to_gpu_indexed_buffer_ebo(&renderer_2d->buffer,
                                    renderer_2d->indices, size_indices, NULL);
    if (ebo_result == 0)
    {
        return (0);
    }

    renderer_2d->count_vertices = 0;
    renderer_2d->count_indices = 0;

    return (1);
}

bool_u32 renderer_initialize_debug_drawing(RenderContext* renderer, ScratchBuffer* transient)
{
    assert(renderer);
    assert(transient);

    ShaderProgram program_debug = shader_program_create_from_paths("debug.vs", "debug.fs", transient);
    assert(program_debug.id != 0);

    assert(renderer_create_gpu_buffer(&renderer->debug_geometry_buffer, MiB(1)));

    // configure for GL_LINES
    glBindVertexArray(renderer->debug_geometry_buffer.VAO);
    glBindBuffer(GL_ARRAY_BUFFER, renderer->debug_geometry_buffer.VBO);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float32), (void*)0);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);

    renderer->debug_shader = program_debug;
    renderer->debug_draw_geometry = (0);
    renderer->debug_initialized = (1);

    return (1);
}

bool_u32 renderer_debug_draw_3d_line(RenderContext* renderer, vec3_f32 p1, vec3_f32 p2)
{
    assert(renderer);    
    if (renderer->debug_initialized)
    {
        float32 buf[6] = {p1.x, p1.y, p1.z, p2.x, p2.y, p2.z};
        assert(renderer_send_data_to_gpu_buffer(&renderer->debug_geometry_buffer,
                                                (void*)buf, sizeof(buf), NULL));
        renderer->debug_draw_geometry = (1);
        return (1);
    }
    return (0);
}

bool_u32 renderer_debug_draw_anchor_at_world_center(RenderContext* renderer, vec3_f32 where)
{
    assert(renderer);    
    if (renderer->debug_initialized)
    {
        float32 buf[18];

        // X AXIS
        buf[0] = 0.0f;
        buf[1] = 0.0f; 
        buf[2] = 0.0f;
        buf[3] = 1.0f;
        buf[4] = 0.0f;
        buf[5] = 0.0f;

        // Y AXIS
        buf[6] = 0.0f;
        buf[7] = 0.0f; 
        buf[8] = 0.0f;
        buf[9] = 0.0f;
        buf[10] = 1.0f;
        buf[11] = 0.0f;

        // Z AXIS
        buf[12] = 0.0f;
        buf[13] = 0.0f; 
        buf[14] = 0.0f;
        buf[15] = 0.0f;
        buf[16] = 0.0f;
        buf[17] = 1.0f;
        assert(renderer_send_data_to_gpu_buffer(&renderer->debug_geometry_buffer,
                                                (void*)buf, sizeof(buf), NULL));
        renderer->debug_draw_geometry = (1);
        return (1);
    }
    return (0);
}

bool_u32 register_render_command(RenderContext* renderer, RenderCommand* command, uint32_t group)
{
    assert(renderer);
    assert(command);
    assert(group >= RENDER_GROUP_DEFAULT && group < RENDER_GROUP_COUNT);

    if (renderer->groups[group].command_count < MAX_COMMANDS_PER_GROUP)
    {
        renderer->groups[group].commands[renderer->groups[group].command_count] = *command;
        renderer->groups[group].command_count++;

        return 1;
    }

    return 0;
} 

GPUIndexedBuffer renderer_create_and_configure_indexed_chunk_buffer(uint64_t vbo_size, uint64_t ebo_size)
{
    GPUIndexedBuffer chunk_buffer = {0};

    if (!renderer_create_gpu_indexed_buffer(&chunk_buffer, vbo_size, ebo_size))
    {
        return chunk_buffer;
    }

    // now tell opengl how to interpret this data.
    glBindVertexArray(chunk_buffer.VAO);
    glBindBuffer(GL_ARRAY_BUFFER, chunk_buffer.VBO);

    // attrib 0 pos
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8*sizeof(float32), (void*)0);
    glEnableVertexAttribArray(0);

    // attrib 1 normal
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8*sizeof(float32), (void*)(3*sizeof(float32)));
    glEnableVertexAttribArray(1);

    // attrib 2 uv
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8*sizeof(float32), (void*)(6*sizeof(float32)));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);

    return chunk_buffer;
}

// NOTE(eter): OLD
GPUBuffer renderer_create_and_configure_chunk_buffer(uint64_t size)
{
    GPUBuffer chunk_buffer = {0};
    
    if (!renderer_create_gpu_buffer(&chunk_buffer, size))
    {
        return chunk_buffer;
    }

    // now tell opengl how to interpret this data.
    glBindVertexArray(chunk_buffer.VAO);
    glBindBuffer(GL_ARRAY_BUFFER, chunk_buffer.VBO);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 12, 0);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);

    return chunk_buffer;
}

// glUseProgram — bind your shader program
// glUniformMatrix4fv — upload the transform matrix per chunk to the shader
// glBindVertexArray — bind the VAO that describes your chunk buffer layout
// glDrawArrays(GL_TRIANGLES, first, count) — draw each chunk using its range's start and count

// That's the minimal set for your loop — bind VAO once outside the loop,
// then for each chunk upload its matrix and call glDrawArrays.

bool_u32 renderer_init(RenderContext* renderer,
                       render_settings settings,
                       ScratchBuffer* permanent,
                       ScratchBuffer* transient)
{
    assert(renderer);
    assert(transient);

    ShaderProgram program_default = shader_program_create_from_paths("default.vs", "default.fs", transient);
    assert(program_default.id != 0);

    ShaderProgram program_chunk = shader_program_create_from_paths("chunk.vs", "chunk.fs", transient);
    assert(program_chunk.id != 0);

    ShaderProgram program_screen = shader_program_create_from_paths("screen.vs", "screen.fs", transient);
    assert(program_screen.id != 0);

    Framebuffer target;
    assert(gl_framebuffer_create(&target, settings.render_width, settings.render_height));

    Framebuffer ui_target;
    assert(gl_framebuffer_create(&ui_target, 800, 600));

    assert(renderer_create_basic_static_meshes());
    assert(renderer_initialize_2d_subsystem(&renderer->renderer_2d, permanent, transient));
    assert(renderer_initialize_debug_drawing(renderer, transient));

    renderer->shader_default = program_default;
    renderer->shader_chunk = program_chunk;
    renderer->shader_screen = program_screen;
    renderer->target = target;
    renderer->ui_target = ui_target;
    renderer->window_width = settings.window_width;
    renderer->window_height = settings.window_height;

    //configure global opengl state
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_MULTISAMPLE);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);
    glClearColor(0.7f, 0.7f, 0.7f, 1.0f);

    return (1);
}

render_settings renderer_get_render_settings(RenderContext* renderer)
{
    assert(renderer);
    render_settings settings;
    settings.render_width = renderer->target.width;
    settings.render_height = renderer->target.height;
    settings.window_width = renderer->window_width;
    settings.window_height = renderer->window_height;
    return settings;
}

struct ChunksRenderData
{
    GPUIndexedBuffer gpu_buffer;
    uint32_t slot_size_gpu;
    uint32_t num_of_chunks;
    // NOTE: maybe a better to compute transforms on the shader side?
    mat4x4_f32* transforms;
    uint32_t* indices_count;
};



void renderer_flush(RenderContext* renderer,
                    mat4x4_f32* view,
                    mat4x4_f32* projection,
                    mat4x4_f32* view_2d, 
                    mat4x4_f32* projection_2d, 
                    ChunksRenderData chunk_render_data,
                    GPUTexture sprite_sheet)
{
    assert(renderer);
    assert(view);
    assert(projection);
    assert(view_2d);
    assert(projection_2d);

    glClearColor(0.47f, 0.66f, 1.0f, 1.0f);
    glBindFramebuffer(GL_FRAMEBUFFER, renderer->target.id);
    glViewport(0, 0, renderer->target.width, renderer->target.height);  // "comments are alwyas out of date." - Jonathan Blow <3
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);                 // But this never will.
#if 0
    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
#endif

#if 1 // TEXTURED CHUNKS REGION
    {
        // NEVER DO THIS IN A LOOP :D
        GLint m_loc = glGetUniformLocation(renderer->shader_chunk.id, "m");
        GLint v_loc = glGetUniformLocation(renderer->shader_chunk.id, "v");
        GLint p_loc = glGetUniformLocation(renderer->shader_chunk.id, "p");
        GLint tex_loc = glGetUniformLocation(renderer->shader_chunk.id, "our_texture");

        assert(m_loc != -1);
        assert(v_loc != -1);
        assert(p_loc != -1);
        assert(tex_loc != -1);

        glProgramUniformMatrix4fv(renderer->shader_chunk.id, v_loc, 1, GL_FALSE, (float*)view->m);
        glProgramUniformMatrix4fv(renderer->shader_chunk.id, p_loc, 1, GL_FALSE, (float*)projection->m);

        glProgramUniform1i(renderer->shader_chunk.id, tex_loc, 0);

        glUseProgram(renderer->shader_chunk.id);

        glActiveTexture(GL_TEXTURE0); 
        glBindTexture(GL_TEXTURE_2D, sprite_sheet.id);

        glBindVertexArray(chunk_render_data.gpu_buffer.VAO);

        for (int i = 0; i < chunk_render_data.num_of_chunks; i++)
        {
            mat4x4_f32* m = (chunk_render_data.transforms + i); 
            glProgramUniformMatrix4fv(renderer->shader_chunk.id, m_loc, 1, GL_FALSE, (float*)m->m);
            uint32_t indices_count = *(chunk_render_data.indices_count + i);

            //uint64_t raw_byte_offset = (uint64_t)i * chunk_render_data.slot_size_gpu;
            //glDrawElements(GL_TRIANGLES, indices_count, GL_UNSIGNED_INT, (void*)(uintptr_t)(i * chunk_render_data.slot_size_gpu));

            // indices are 0-based per chunk, but VBO slot for chunk i starts at:
                                                   //sizeof(Vertex) THIS HARDCODED!
            uint32_t base_vertex = (i * chunk_render_data.slot_size_gpu) / 32;

            glDrawElementsBaseVertex( // NOTE: Explanation at the bottom.
                GL_TRIANGLES,
                indices_count,
                GL_UNSIGNED_INT,
                (void*)(uintptr_t)(i * chunk_render_data.slot_size_gpu), // EBO offset
                base_vertex // added to every index before fetching from VBO
            );
        }

        glBindTexture(GL_TEXTURE_2D, 0);
        glBindVertexArray(0);
    }
#endif

    GLint m_loc = glGetUniformLocation(renderer->shader_default.id, "m");
    GLint v_loc = glGetUniformLocation(renderer->shader_default.id, "v");
    GLint p_loc = glGetUniformLocation(renderer->shader_default.id, "p");
    assert(m_loc != -1);
    assert(v_loc != -1);
    assert(p_loc != -1);

    glProgramUniformMatrix4fv(renderer->shader_default.id, v_loc, 1, GL_FALSE, (float*)view->m);
    glProgramUniformMatrix4fv(renderer->shader_default.id, p_loc, 1, GL_FALSE, (float*)projection->m);

    glUseProgram(renderer->shader_default.id);

    // group draw.
    for (int curr_group = 0; curr_group < RENDER_GROUP_COUNT; curr_group++)
    {
        for (int curr_command = 0; curr_command < renderer->groups[curr_group].command_count; curr_command++)
        {
            RenderCommand command = renderer->groups[curr_group].commands[curr_command];
            GPUMesh mesh = static_meshes[command.gpu_mesh];
            mat4x4_f32 model = command.model;

            glProgramUniformMatrix4fv(renderer->shader_default.id, m_loc, 1, GL_FALSE, (float*)model.m);
            glBindVertexArray(mesh.VAO);
            glDrawArrays(GL_TRIANGLES, 0, mesh.vertex_count);
        }

        renderer->groups[curr_group].command_count = 0;
    }

    // DEBUG DRAWING
    if (renderer->debug_initialized && renderer->debug_draw_geometry)
    {
        GLint debug_m_loc = glGetUniformLocation(renderer->debug_shader.id, "m");
        GLint debug_v_loc = glGetUniformLocation(renderer->debug_shader.id, "v");
        GLint debug_p_loc = glGetUniformLocation(renderer->debug_shader.id, "p");
        assert(debug_m_loc != -1);
        assert(debug_v_loc != -1);
        assert(debug_p_loc != -1);

        glProgramUniformMatrix4fv(renderer->debug_shader.id, debug_v_loc, 1, GL_FALSE, (float*)view->m);
        glProgramUniformMatrix4fv(renderer->debug_shader.id, debug_p_loc, 1, GL_FALSE, (float*)projection->m);

        glLineWidth(4.0f);

        mat4x4_f32 identity;
        mat4x4_f32_identity(&identity);
        glProgramUniformMatrix4fv(renderer->debug_shader.id, debug_m_loc, 1, GL_FALSE, (float*)identity.m);

        glUseProgram(renderer->debug_shader.id);
        glBindVertexArray(renderer->debug_geometry_buffer.VAO);
        glDrawArrays(GL_LINES, 0, renderer->debug_geometry_buffer.size / sizeof(vec3_f32));

        glLineWidth(1.0f);
        glUseProgram(0);
        glBindVertexArray(0);

        renderer->debug_geometry_buffer.size = 0;
        renderer->debug_draw_geometry = (0);
    }

#if 1 /* renderer_2d */
    Renderer2D* renderer_2d = &renderer->renderer_2d;

    assert(renderer_2d->target != NULL);
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glBindFramebuffer(GL_FRAMEBUFFER, renderer_2d->target->id);
    glViewport(0, 0, renderer_2d->target->width, renderer_2d->target->height);
    glClear(GL_COLOR_BUFFER_BIT);

    GLint m_loc_2d = glGetUniformLocation(renderer_2d->shader.id, "m");
    GLint v_loc_2d = glGetUniformLocation(renderer_2d->shader.id, "v");
    GLint p_loc_2d = glGetUniformLocation(renderer_2d->shader.id, "p");
    assert(m_loc_2d != -1);
    assert(v_loc_2d != -1);
    assert(p_loc_2d != -1);

    mat4x4_f32 identity;
    mat4x4_f32_identity(&identity);

    glProgramUniformMatrix4fv(renderer_2d->shader.id, m_loc_2d,
        1, GL_FALSE, (float*)identity.m);
    glProgramUniformMatrix4fv(renderer_2d->shader.id, v_loc_2d,
        1, GL_FALSE, (float*)identity.m);
    glProgramUniformMatrix4fv(renderer_2d->shader.id, p_loc_2d,
        1, GL_FALSE, (float*)identity.m);

    glUseProgram(renderer_2d->shader.id);
    glBindVertexArray(renderer_2d->buffer.VAO);

    glDrawElements(GL_TRIANGLES,
        renderer_2d->count_indices, GL_UNSIGNED_SHORT, (void*)0);

    glUseProgram(0);
    glBindVertexArray(0);

    // now draw this onto main target.
#endif /* renderer_2d */ 

    // now bind back to default framebuffer and draw a quad plane with the attached framebuffer color texture
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
#if 1
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
#endif
    glViewport(0, 0, renderer->window_width, renderer->window_height);
    glClear(GL_DEPTH_BUFFER_BIT);

    glUseProgram(renderer->shader_screen.id);
    glBindVertexArray(static_meshes[R_MESH_STATIC_QUAD].VAO);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, renderer->target.color_texture);	// use the color attachment texture as the texture of the quad plane
    glDrawArrays(GL_TRIANGLES, 0, static_meshes[R_MESH_STATIC_QUAD].vertex_count);
}
// Explanation on the desktop XD
