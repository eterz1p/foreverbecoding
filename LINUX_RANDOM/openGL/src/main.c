#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <cglm/call.h>

#include "texture.h"
#include "mesh.h"
#include "shader.h"

#include "cube.h"

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include <math.h>

#define M_PI 3.14159265358979323846

void process_input(GLFWwindow *window, float* MY_TEST);
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void MY_PRINT_GL_INFO();
void cglm_cheat_sheet(void);
float degree_to_radians(float degrees);

double clamp(double d, double min, double max);

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

float triangle[] = {
  //XYZ                  // COLORS           // TEXTURE COORDS
	-1.0f, -1.0f, 0.0f,    1.0f, 0.0f, 0.0f,   0.0f, 0.0f,  // bottom left; 
	1.0f, -1.0f, 0.0f,     0.0f, 1.0f, 0.0f,   1.0f, 0.0f,  // bottom right;
	0.0f, 0.0f, 0.0f,      0.0f, 0.0f, 1.0f,   0.5f, 1.0f,  // top-middle;
};

float triangle_wall[] = {
  //XYZ                  // COLORS  
	-1.0f, 1.0f, 0.0f,    1.0f, 0.0f, 0.0f, // bottom left; 
	-1.0f, -1.0f, 0.0f,   0.0f, 1.0f, 0.0f, // bottom right;
	0.0f, 0.0f, 0.0f,     0.0f, 0.0f, 1.0f, // top-middle;
};

vertex_attrib triange_attribs[] = {
  {0, 3, 0},
  {1, 3, 3},
};

// FACE 

float face[] = {       // rgb              // texture coords
  -0.5f, 0.5f, 0.0f,   1.0f, 0.0f, 0.0f,   0.0f, 1.0f,  
  -0.5f, -0.5f, 0.0f,  0.0f, 1.0f, 0.0f,   0.0f, 0.0f,  
  0.5f, -0.5f, 0.0f,   0.0f, 0.0f, 1.0f,   1.0f, 0.0f,  
  0.5f, 0.5f, 0.0f,    1.0f, 1.0f, 0.0f,   1.0f, 1.0f,
};

vertex_attrib face_attribs[] = {
  {0, 3, 0},
  {1, 3, 3},
  {2, 2, 6},
};

unsigned int face_indices[] = {
  0, 1, 2,
  0, 2, 3, 
};

int main(void)
{
  // Initialize GLFW
	if (!glfwInit()) 
  {
    fprintf(stderr, "ERROR: could not start GLFW3.\n");
    return 1;
  }
  
  // Set minimum required version of OpenGL to 3.3
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

  // Enable core profile of openGL
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  // create window
	GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "LearnOpenGL", NULL, NULL);
	if (window == NULL) 
  {
    fprintf(stderr, "GLFW failed to create a window!\n");
    glfwTerminate();
    return 1;
	}
  glfwMakeContextCurrent(window);
  glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

  // glad: load all OpenGL function pointers
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		fprintf(stderr, "Failed to initialize GLAD!\n");
		glfwTerminate();
		return 1;
	}

  MY_PRINT_GL_INFO();




  texture crate_texture;
  if (texture_create(&crate_texture, "res/textures/container.jpg") > 0) {
    fprintf(stderr, "Failed to load texture!\n");
    glfwTerminate();
    return 1;
  }

  texture wall_texture;
  if (texture_create(&wall_texture, "res/textures/awesomeface.png") > 0) {
    fprintf(stderr, "Failed to load texture!\n");
    glfwTerminate();
    return 1;
  }

  shader_program shader; // Load, Build and compile our shaders //
  int result = shader_program_create(&shader, "res/shaders/shader.vert", "res/shaders/shader.frag");
  if (result > 0) {
    fprintf(stderr, "Failed to create shader program!\n");
    glfwTerminate();
    return 1;
  }

  shader_program cube_shader;
  int result_2 = shader_program_create(&cube_shader, "res/shaders/cube.vert", "res/shaders/cube.frag");
    if (result_2 > 0) {
    fprintf(stderr, "Failed to create shader program!\n");
    glfwTerminate();
    return 1;
  }

  mesh trojkat;
  mesh_create(&trojkat,
              triange_attribs,
              sizeof(triange_attribs) / sizeof(vertex_attrib),
              triangle,
              3,
              6,
              NULL,
              0 );

  mesh trojkat_wall;
  mesh_create(&trojkat_wall,
              triange_attribs,
              sizeof(triange_attribs) / sizeof(vertex_attrib),
              triangle_wall,
              3,
              6,
              NULL,
              0 );

  mesh face_mesh;
  mesh_create(&face_mesh,
               triange_attribs,
               sizeof(triange_attribs) / sizeof(vertex_attrib),
               face,
               4,
               6,
               face_indices,
               sizeof(face_indices) / sizeof(unsigned int) );

  mesh face_texture_mesh;
  mesh_create(&face_texture_mesh,
               face_attribs,
               sizeof(face_attribs) / sizeof(vertex_attrib),
               face,
               4,
               8,
               face_indices,
               sizeof(face_indices) / sizeof(unsigned int) );

  mesh cube_mesh;
  mesh_create(&cube_mesh,
               cube_attributes,
               2,
               cube,
               8,
               6,
               cube_indices,
               sizeof(cube_indices) / sizeof(unsigned int));


  glPolygonMode(GL_FRONT_AND_BACK, GL_FILL); // normal mode


  // cglm_cheat_sheet();
  // fflush(stdout);

  // mat4 model = GLM_MAT4_IDENTITY_INIT;
  // glmc_rotate(model, glm_rad(-55.0f), (vec3){1.0f, 0.0f, 0.0f}); 

  // mat4 view = GLM_MAT4_IDENTITY_INIT;
  // glmc_translate(view, (vec3){0.0f, 0.0f, -3.0f});

  // mat4 projection = GLM_MAT4_IDENTITY_INIT;
  // glm_frustum(-0.0552f, 0.0552f, -0.0414f, 0.0414f, 0.1f, 100.0f, projection);

  float MY_TEST = 1.0f;

  
  mat4 matZ = GLM_MAT4_IDENTITY_INIT;
  mat4 matX = GLM_MAT4_IDENTITY_INIT; 
  mat4 scale = GLM_MAT4_IDENTITY_INIT;
  mat4 translation = GLM_MAT4_IDENTITY_INIT;

  float radians = degree_to_radians(1.0f);

  // around Z axis;
  matZ[0][0] = cos(radians);
  matZ[1][0] = -sin(radians);
  matZ[0][1] = sin(radians);
  matZ[1][1] = cos(radians);

  // around X axis;
  matX[1][1] = cos(radians);
  matX[2][1] = -sin(radians);
  matX[1][2] = sin(radians);
  matX[2][2] = cos(radians);

  // scale
  scale[0][0] = 2.0f;
  scale[1][1] = 2.0f;
  scale[2][2] = 2.0f;



  // [in] eye eye vector
  // [in] center center vector
  // [in] up up vector
  // [out] dest result matrix


  vec3 eye = {0.0f, 0.0f, 10.0f};   
  vec3 center = {0.0f, 0.0f, 0.0f};   // Looking at origin  
  vec3 up = {0.0f, 1.0f, 0.0f};       // Y-axis is up
  mat4 view_matrix = GLM_MAT4_IDENTITY_INIT;

  glmc_lookat(eye, center, up, view_matrix);

  glmc_mat4_print(view_matrix, stdout);
  fflush(stdout);

  // Add this to your code:
    mat4 projection;
    glm_perspective(glm_rad(45.0f),     // 45° field of view
                    (float)SCR_WIDTH/(float)SCR_HEIGHT,         // aspect ratio  
                    1.0f,                // near plane
                    100.0f,              // far plane
                    projection);




  glm_mat4_mulN((mat4* []){&matZ, &matX, &scale}, 3, translation);

  // mat_identity[0][0] = 2.0f;  // [00 10 20 30]
  // mat_identity[1][1] = 2.0f;  // [01 11 21 31]
  // mat_identity[2][2] = 2.0f;  // [02 12 22 32]
  // mat_identity[3][3] = 2.0f;  // [03 13 23 33]

  glmc_mat4_print(translation, stdout);
  fflush(stdout);

  int width, height;
  glfwGetWindowSize(window, &width, &height);

  //glEnable(GL_CULL_FACE);
  //glEnable(GL_DEPTH_TEST);

  //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
// // enable depth + face culling (enable culling after you verify geometry)
glEnable(GL_DEPTH_TEST);
glDepthFunc(GL_LESS);

glEnable(GL_CULL_FACE);
glCullFace(GL_BACK);
glFrontFace(GL_CCW);

// choose fill mode in normal use:
glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

  while (!glfwWindowShouldClose(window))
  {
    // input
    process_input(window, &MY_TEST);

    // glfwGetWindowSize(window, &width, &height);
    // printf("WIDTH: %d, HEIGTH: %d\n", width, height);
    // fflush(stdout);

    // render
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
   // glClear(GL_COLOR_BUFFER_BIT);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    shader_use(&cube_shader);

    // float time_value = glfwGetTime();
    // float green_value = sin(time_value) / 2.0f + 0.5f; // keeps the range beetween 0 and 1 (perfect for RGB :D)
    // float red_value = cos(time_value) / 2.0f + 0.5f;
    // shader_set_float_vec3_uniform(&shader, "our_color", red_value, green_value, red_value);

    // shader_set_int_uniform(&shader, "texture_1", 0);
    // shader_set_int_uniform(&shader, "texture_2", 1);

    // shader_set_float_uniform(&shader, "mix_me", red_value);

    // shader_update_model_matrix(&shader, &model[0][0]);
    // shader_update_view_matrix(&shader, &view[0][0]);
    // shader_update_projection_matrix(&shader, &projection[0][0]);
    // shader_update_MY_TEST(&shader, MY_TEST);

    shader_set_float_uniform(&cube_shader, "fly", MY_TEST);


    shader_set_matrix4fv_uniform(&cube_shader, "translation", &translation[0][0]);
    shader_update_view_matrix(&cube_shader, &view_matrix[0][0]);
    shader_update_projection_matrix(&cube_shader, &projection[0][0]);



    //  *  REBINDING TAKES TIME!w
    //  *  KEEP REALTED OBJECTS GROUPED TOOGETHER!
    //  *  I love programming :D !!!!!

    // texture_bind(&crate_texture, 0);  // THIS WORKS
    // texture_bind(&wall_texture, 1);
    // mesh_bind(&face_texture_mesh);    // END OF THIS WORKS



    mesh_bind(&cube_mesh);
    glDrawElements(GL_TRIANGLES, (sizeof(cube_indices) / sizeof(unsigned int)), GL_UNSIGNED_INT, 0);

    //glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

    // glfw: swap buffers and poll IO events 4
    // (keys pressed/released, mouse moved etc.)
    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  // cleanup.
  mesh_destroy(&face_mesh);
  mesh_destroy(&trojkat);
  mesh_destroy(&trojkat_wall);

  texture_destroy(&crate_texture);
  texture_destroy(&wall_texture);
  
  shader_program_destroy(&shader);

  glfwTerminate();
  return 0;
}

void process_input(GLFWwindow *window, float* MY_TEST)
{
  // Polling → you explicitly check the key state every frame.
  // Callback → GLFW calls your function only when the key state changes.

  // THIS IS POLLING
  if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
    glfwSetWindowShouldClose(window, true);

  if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
    *MY_TEST -= 0.001f;
    printf("W\n");
    fflush(stdout);
  }

  if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
    *MY_TEST += 0.001f;
    printf("S\n");
    fflush(stdout);
  }
}


// glfw: whenever the window size changed (by OS or user resize) this callback function executes
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
  (void)window;
  glViewport(0, 0, width, height);
}

void MY_PRINT_GL_INFO()
{
  GLint max_texture_units;

  printf( "Renderer: %s.\n", glGetString( GL_RENDERER ) );
  printf( "OpenGL version supported %s.\n", glGetString( GL_VERSION ) );
	printf( "GLSL Version: %s.\n", glGetString(GL_SHADING_LANGUAGE_VERSION));
	printf( "Vendor: %s.\n", glGetString(GL_VENDOR));

  glGetIntegerv(GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS, &max_texture_units);
  printf("Max texture units: %d\n", max_texture_units);

  fflush(stdout);
}

double clamp(double d, double min, double max) {
  const double t = d < min ? min : d;
  return t > max ? max : t;
}

float degree_to_radians(float degrees)
{
  return degrees * (M_PI / 180);
}

void cglm_cheat_sheet(void)
{
  vec4 v4;
  mat4 mat_identity;

  v4[0] = 1.0f;
  v4[1] = 0.0f;
  v4[2] = 0.0f;
  v4[3] = 1.0f;


  glmc_mat4_identity(mat_identity);

  // Remember: matrix[column][row] - column first, then row!*
  //           *at least in CGLM and openGL expects it

  // mat_identity[0][0] = 2.0f;  // [00 10 20 30]
  // mat_identity[1][1] = 2.0f;  // [01 11 21 31]
  // mat_identity[2][2] = 2.0f;  // [02 12 22 32]
  // mat_identity[3][3] = 2.0f;  // [03 13 23 33]

  //   mat4 transform = GLM_MAT4_IDENTITY_INIT;

  // // Order matters! Typically: Scale -> Rotate -> Translate
  // glm_scale(transform, (vec3){2.0f, 2.0f, 2.0f});     // Make 2x bigger
  // glm_rotate(transform, angle, (vec3){0, 1, 0});       // Rotate around Y
  // glm_translate(transform, (vec3){5.0f, 0.0f, 0.0f}); // Move right

  // // Now the object is: scaled 2x, rotated, then moved 5 units right

  // // Uniform scaling (same for all axes)
  // glm_scale_uni(matrix, 2.0f);  // Same as (2,2,2)

  // // Non-uniform scaling  
  // glm_scale(matrix, (vec3){3.0f, 1.0f, 0.5f});  // Wide, normal height, thin

  // // Scale individual axes
  // glm_scale_x(matrix, 2.0f);  // Only scale X
  // glm_scale_y(matrix, 0.5f);  // Only scale Y
  // glm_scale_z(matrix, 3.0f);  // Only scale Z

  glmc_translate(mat_identity, (vec3){1.0f, 1.0f, 0.0f});

  glmc_mat4_print(mat_identity, stdout);

  vec4 result;
  glmc_mat4_mulv(mat_identity, v4, result);

  glmc_vec4_print(result, stdout);

  glmc_scale(mat_identity, (vec3){0.5f, 0.5f, 0.5f});

  glmc_rotate(mat_identity, 90.0f, (vec3){0.0f, 0.0f, 1.0f});

  glmc_mat4_print(mat_identity, stdout);


  
}
