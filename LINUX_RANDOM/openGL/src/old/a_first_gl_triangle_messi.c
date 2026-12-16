#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <stdio.h>
#include <stdbool.h>

// prototypes
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow *window); 
int shader_compile_error(unsigned int shader);

// settings
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

// input vertex data
float vertices[] = {
	-0.5f, -0.5f, 0.0f,
	0.5f, -0.5f, 0.0f,
	0.0, 0.5f, 0.0,
}; 

// vertex shader source.
const char *vertexShaderSource = "#version 460 core\n"
    "layout (location = 0) in vec3 aPos;\n"
    "void main()\n"
    "{\n"
    "  gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0f);\n"
    "}\0";

// fragment shader source.
const char*fragmentShaderSource = "#version 460 core\n"
		"out vec4 frag_color;\n"
		"void main()\n"
		"{\n"
		"  frag_color = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
		"}\0";

int main(int argc, char* argv[])
{
	// initialize GLFW
	if (!glfwInit()) {
    fprintf(stderr, "ERROR: could not start GLFW3.\n");
    return 1;
  }

	// set minimum required version of OpenGL to 3.3
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

	// enable core profile of openGL
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	// create window
	GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "LearnOpenGL", NULL, NULL);
	if (window == NULL) {
		fprintf(stderr, "GLFW failed to create a window!\n");
		glfwTerminate();
		return 1;
	}

	// make the context of our window the main context on the current thread. 
	glfwMakeContextCurrent(window);

	// initialize GLAD to create openGL functions prototypes (something like that)
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		fprintf(stderr, "Failed to initialize GLAD!\n");
		glfwTerminate();
		return 1;
	}

  // Try to call some OpenGL functions, and print some more version info.
  printf( "Renderer: %s.\n", glGetString( GL_RENDERER ) );
  printf( "OpenGL version supported %s.\n", glGetString( GL_VERSION ) );
	printf( "GLSL Version: %s.\n", glGetString(GL_SHADING_LANGUAGE_VERSION));
	printf( "Vendor: %s.\n", glGetString(GL_VENDOR));

	// create a callback associated with glfw that gets triggered on window resize
	// im not sure here tho
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback); 

	glClearColor(0.2f, 0.3f, 0.3f, 1.0f); // set the color openGL will use for screen clearing

/////

	unsigned int VAO; // create the VAO
	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);

	// generates just a buffer plain in memory
	unsigned int VBO; // vertex buffer object, referenced by ID (actual array is stored inside, (encapsulation duhh))
	glGenBuffers(1, &VBO);
	
	// binds this buffer to as GL_ARRAY_BUFFER you can have only one at a time
	// so not other buffer can be bound to GL_ARRAY_BUFFER (it can but this buffer will be left unbound)
	// Think of each binding target as having a single "currently active" slot.
	glBindBuffer(GL_ARRAY_BUFFER, VBO);

	// we send the vertex plain data to this buffer of our choicex
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);


	// now we tell openGL how to interpret the data in VBO currently bound to 
	// GL_ARRAY_BUFFER. 
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);


	// VERTEX SHADER 

	//create shader object 
	unsigned int vertex_shader; // again referenced by ID
	vertex_shader = glCreateShader(GL_VERTEX_SHADER); // create by specifying type of the shader!

	// associate the vertex shader objects with our source code of the shader.
	glShaderSource(vertex_shader, 1, &vertexShaderSource, NULL);
	glCompileShader(vertex_shader); // finally compile it. (wich happens at run time?)

	// we check for any errors with shader compilation \/

	if (shader_compile_error(vertex_shader)) {
		glfwTerminate();
		return 1;
	}

	// int success;
	// char info_log[512];
	// glGetShaderiv(vertex_shader, GL_COMPILE_STATUS, &success);
	// if (!success) {
	// 	glGetShaderInfoLog(vertex_shader, 512, NULL, info_log);
	// 	fprintf(stderr, "ERROR! Vertex shader compilation failed! Message: %s\n", info_log);
	// 	glfwTerminate();
	// 	return 1;
	// }
	/////// end of error checking


	// Fragment shader //
	// here same steps as above shader.
	unsigned int fragment_shader;
	fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);

	glShaderSource(fragment_shader, 1, &fragmentShaderSource, NULL);
	glCompileShader(fragment_shader);

	if (shader_compile_error(fragment_shader)) {
		glfwTerminate();
		return 1;
	}

	// now we create a shader program wich essentialy links
	//  all of the shaders together to create sort of a pipeline.

	unsigned int shader_program; // same story as before.
	shader_program = glCreateProgram();

	// we attach our shaders to this newly created shader program.
	glAttachShader(shader_program, vertex_shader);
	glAttachShader(shader_program, fragment_shader);

	// now finally we can link the program.
	glLinkProgram(shader_program);

	// error check for linking the shader programs together.
	int shader_success;
	char info_buff[512];
	glGetProgramiv(shader_program, GL_LINK_STATUS, &shader_success);
	if (!shader_success) {
		glGetProgramInfoLog(shader_program, sizeof(info_buff), NULL, info_buff);
		printf("ERROR HERE: %s\n", info_buff);
		glfwTerminate();
		return 1;
	}
	////////////// This shoudl be a function ngl

	// we can safely delete the shader objects after we are done.
	glDeleteShader(vertex_shader);
	glDeleteShader(fragment_shader);  


	
	// rendering loop 
	while(!glfwWindowShouldClose(window))
	{
		processInput(window);

		glClear(GL_COLOR_BUFFER_BIT);
		
		glUseProgram(shader_program);
		glBindVertexArray(VAO);
		glDrawArrays(GL_TRIANGLES, 0, 3);

		glfwSwapBuffers(window);  
		glfwPollEvents();  
	}

	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
	glDeleteProgram(shader_program);

	glfwTerminate();
	return 0;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
} 

void processInput(GLFWwindow *window)
{
  if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
			glfwSetWindowShouldClose(window, true);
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


