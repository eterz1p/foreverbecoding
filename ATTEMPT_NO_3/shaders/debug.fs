#version 460 core

out vec4 color;
in vec3 line_color;

void main()
{
    color = vec4(line_color, 0.0);
}