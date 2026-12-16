#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <stdio.h>
#include <stdbool.h>

void process_input(GLFWwindow *window);
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
int shader_compile_error(unsigned int shader);
int shader_program_link_error(unsigned int program);
void print_gl_info();

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

const char *vertexShaderSource = "#version 330 core\n"
    "layout (location = 0) in vec3 aPos;\n"
    "void main()\n"
    "{\n"
    "   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
    "}\0";
const char *fragmentShaderSource = "#version 330 core\n"
    "out vec4 FragColor;\n"
    "void main()\n"
    "{\n"
    "   FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
    "}\n\0";

// input vertex data
const float vertices[] = { // triangle
	-0.5f, -0.5f, 0.0f,
	0.5f, -0.5f, 0.0f,
	0.0f, 0.5f, 0.0f,
};

const float square_vertices[] = {
  0.5f, 0.5f, 0.0f,
  -0.5f, 0.5f, 0.0f,
  -0.5f, -0.5f, 0.0f,
  0.5f, -0.5f, 0.0f, 
};

const unsigned int indicies[] = {
  0, 1, 2,
  0, 2, 3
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

  print_gl_info();
  
  // Build and compile our shaders //

  // Vertex shader
  unsigned int vertex_shader = glCreateShader(GL_VERTEX_SHADER);
  glShaderSource(vertex_shader, 1, &vertexShaderSource, NULL);
  glCompileShader(vertex_shader);

  if (shader_compile_error(vertex_shader)) {
    glfwTerminate();
		return 1;
  }

  // Fragment shader
  unsigned int fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);
  glShaderSource(fragment_shader, 1, &fragmentShaderSource, NULL);
  glCompileShader(fragment_shader);

  if (shader_compile_error(fragment_shader)) {
    glfwTerminate();
		return 1;
  }

  // Link shaders together
  unsigned int shader_program = glCreateProgram();
  glAttachShader(shader_program, vertex_shader);
  glAttachShader(shader_program, fragment_shader);
  glLinkProgram(shader_program);

  if (shader_program_link_error(shader_program)) {
    glfwTerminate();
    return 1;
  }

  // we can safely delete the shader objects after we are done.
	glDeleteShader(vertex_shader);
	glDeleteShader(fragment_shader);  

  // Set up VAO and VBO //
  // set up vertex buffer and configure vertex attributes

  // generate VAO and ABO objects.
  unsigned int VAO, VAO_SQUARE, VBO, VBO_SQUARE, EBO;
  glGenVertexArrays(1, &VAO);
  glGenVertexArrays(1, &VAO_SQUARE);
  glGenBuffers(1, &EBO);
  glGenBuffers(1, &VBO);
  glGenBuffers(1, &VBO_SQUARE);

  // bind the Vertex Array Object first, 
  // then bind and set vertex buffer(s),
  // and then configure vertex attributes(s).
  glBindVertexArray(VAO);

  glBindBuffer(GL_ARRAY_BUFFER, VBO);
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

  // configuring vertex attributes we tell open gl
  // how to interpret the data stored in VBO.
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

  glBindVertexArray(VAO_SQUARE);

  glBindBuffer(GL_ARRAY_BUFFER, VBO_SQUARE);
  glBufferData(GL_ARRAY_BUFFER, sizeof(square_vertices), square_vertices, GL_STATIC_DRAW);

  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indicies), indicies, GL_STATIC_DRAW);

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
  glEnableVertexAttribArray(0);

  // note that this is allowed, the call to glVertexAttribPointer
  // registered VBO as the vertex attribute's bound vertex buffer 
  // object so afterwards we can safely unbind
  // glBindBuffer(GL_ARRAY_BUFFER, 0); 

  // You can unbind the VAO afterwards so other VAO calls won't
  // accidentally modify this VAO, but this rarely happens. 
  // Modifying other VAOs requires a call to glBindVertexArray anyways
  // so we generally don't unbind VAOs (nor VBOs) when it's not directly necessary.
  // glBindVertexArray(0);

  glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); //wireframe

  //glPolygonMode(GL_FRONT_AND_BACK, GL_FILL); // normal mode

  while (!glfwWindowShouldClose(window))
  {
    // input
    process_input(window);

    // render
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    // draw our first triangle
    glUseProgram(shader_program);

    // glBindVertexArray(VAO_SQUARE);
    // glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, 3);

    // glfw: swap buffers and poll IO events 4
    // (keys pressed/released, mouse moved etc.)
    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  // cleanup.
  glDeleteVertexArrays(1, &VAO);
  glDeleteBuffers(1, &VBO);
  glDeleteProgram(shader_program);

  glfwTerminate();
  return 0;
}

void process_input(GLFWwindow *window)
{
  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    glfwSetWindowShouldClose(window, true);
}

// glfw: whenever the window size changed (by OS or user resize) this callback function executes
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
  glViewport(0, 0, width, height);
}

void print_gl_info()
{
  printf( "Renderer: %s.\n", glGetString( GL_RENDERER ) );
  printf( "OpenGL version supported %s.\n", glGetString( GL_VERSION ) );
	printf( "GLSL Version: %s.\n", glGetString(GL_SHADING_LANGUAGE_VERSION));
	printf( "Vendor: %s.\n", glGetString(GL_VENDOR));
}

int shader_compile_error(unsigned int shader)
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

int shader_program_link_error(unsigned int program)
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
