#include "shader.h"
#include "file_read.h"

#include <glad/glad.h>

#include <stdlib.h>
#include <stddef.h>
#include <stdio.h>

static int shader_compile_error(unsigned int shader);
static int shader_program_link_error(unsigned int program);

int shader_program_create( shader_program* program,
                           const char* vert_path,
                           const char* frag_path )
{
  program->id = 0;
  program->vert_source_code = NULL;
  program->frag_source_code = NULL;
  program->model_loc        = -1; // -1 open GL convention.
  program->view_loc         = -1;
  program->projection_loc   = -1;
  program->MY_TEST          = -1;

  const char* vert_source = read_file(vert_path);
  if (vert_source == NULL)
    return 1;

  const char* frag_source = read_file(frag_path);
  if (frag_source == NULL) {
    free((char*)vert_source);
    return 1;
  }

  program->vert_source_code = vert_source;
  program->frag_source_code = frag_source;

  unsigned int vert_shader = glCreateShader(GL_VERTEX_SHADER);
  glShaderSource(vert_shader, 1, &vert_source, NULL);
  glCompileShader(vert_shader);

  if (shader_compile_error(vert_shader)) {
    glDeleteShader(vert_shader);  
    shader_program_destroy(program);
    return 1;
  }

  unsigned int frag_shader = glCreateShader(GL_FRAGMENT_SHADER);
  glShaderSource(frag_shader, 1, &frag_source, NULL);
  glCompileShader(frag_shader);

  if (shader_compile_error(frag_shader)) {
    glDeleteShader(vert_shader);  
    glDeleteShader(frag_shader);
    shader_program_destroy(program);
    return 1;
  }

  program->id = glCreateProgram();
  glAttachShader(program->id, vert_shader);
  glAttachShader(program->id, frag_shader);

  glLinkProgram(program->id);

  if (shader_program_link_error(program->id)) {
    glDeleteShader(vert_shader);
	  glDeleteShader(frag_shader); 
    shader_program_destroy(program);
    return 1;
  }

  program->model_loc      = glGetUniformLocation(program->id, "model");
  program->view_loc       = glGetUniformLocation(program->id, "view");
  program->projection_loc = glGetUniformLocation(program->id, "projection");
  program->MY_TEST        = glGetUniformLocation(program->id, "MY_TEST");

  glDeleteShader(vert_shader);
	glDeleteShader(frag_shader); 

  return 0;
}

void shader_use(shader_program* program)
{
  glUseProgram(program->id);
}

void shader_set_float_vec3_uniform( shader_program* program,
                                    const char* name,
                                    float x, float y, float z )
{
  int uniform_location = glGetUniformLocation(program->id, name);
  glUniform3f(uniform_location, x, y, z);
}

void shader_set_float_uniform( shader_program* program,
                               const char* name,
                               float value )
{
  // its better not to glGetUniformLocation every frame.
  int uniform_location = glGetUniformLocation(program->id, name);
  glUniform1f(uniform_location, value);
}

void shader_set_int_uniform( shader_program* program,
                             const char* name,
                             int value )
{
  int uniform_location = glGetUniformLocation(program->id, name);
  glUniform1i(uniform_location, value);
}

void shader_set_matrix4fv_uniform ( shader_program* program, 
                                    const char* name,
                                    float* matrix )
{
  int uniform_location = glGetUniformLocation(program->id, name);
  glUniformMatrix4fv(uniform_location, 1, GL_FALSE, matrix);
}

void shader_update_model_matrix( shader_program* program,
                                 float* matrix )
{
  glUniformMatrix4fv(program->model_loc, 1, GL_FALSE, matrix);
}

void shader_update_view_matrix( shader_program* program,
                                 float* matrix )
{
  glUniformMatrix4fv(program->view_loc, 1, GL_FALSE, matrix);
}

void shader_update_projection_matrix( shader_program* program,
                                      float* matrix )
{
  glUniformMatrix4fv(program->projection_loc, 1, GL_FALSE, matrix);
}

void shader_update_MY_TEST(shader_program* program, float value)
{
  glUniform1f(program->MY_TEST, value);
}


void shader_program_destroy(shader_program* program)
{
  if (program != NULL) {
    glDeleteProgram(program->id);
    program->id = 0;

    program->model_loc      = -1;
    program->view_loc       = -1;
    program->projection_loc = -1;
    program->MY_TEST        = -1;

    if (program->vert_source_code != NULL) {
      free((char*)program->vert_source_code);
      program->vert_source_code = NULL;
    }

    if (program->frag_source_code != NULL) {
      free((char*)program->frag_source_code);
      program->frag_source_code = NULL;
    }
  }
}

static int shader_compile_error(unsigned int shader)
{
	int success;
	char info_log[1024] = {0};

	glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
	if (!success) {
		glGetShaderInfoLog(shader, sizeof(info_log), NULL, info_log);
		fprintf(stderr, "ERROR! Shader compilation failed! Message: %s\n", info_log);
		return 1;
	}
	return 0;
}

static int shader_program_link_error(unsigned int program)
{
  int success;
  char info_log[1024] = {0};

  glGetProgramiv(program, GL_LINK_STATUS, &success);
  if (!success) {
    glGetProgramInfoLog(program, sizeof(info_log), NULL, info_log);
    fprintf(stderr, "ERROR! Shader linking failed! Message: %s\n", info_log);
    return 1;
  }
  return 0;
}