#ifndef MY_SHADER_H
#define MY_SHADER_H

#include <glad/glad.h>

typedef struct shader_program_s {

  unsigned int       id;               // OpenGL like object.

  const char*        vert_source_code; // keep them cus i need to free them
  const char*        frag_source_code;

  GLint              model_loc;            // Uniform locations
  GLint              view_loc;
  GLint              projection_loc;
  GLint              MY_TEST;

} shader_program;

int shader_program_create( shader_program* program,
                           const char* vert_path,
                           const char* frag_path );

void shader_program_destroy(shader_program* program);

void shader_use(shader_program* program);

void shader_set_float_vec3_uniform( shader_program* program,
                                    const char* name,
                                    float x, float y, float z );

void shader_set_float_uniform( shader_program* program,
                               const char* name,
                               float value );

void shader_set_int_uniform( shader_program* program,
                             const char* name,
                             int value );

void shader_set_matrix4fv_uniform ( shader_program* program, 
                                    const char* name,
                                    float* matrix );

void shader_update_uniform_matrix4fv ( shader_program* program,
                                       GLint uniform_location,
                                       float* matrix );

void shader_update_model_matrix( shader_program* program, float* matrix);
void shader_update_view_matrix( shader_program* program, float* matrix);
void shader_update_projection_matrix( shader_program* program, float* matrix);
void shader_update_MY_TEST(shader_program* program, float value);

#endif /* MY_SHADER_H */