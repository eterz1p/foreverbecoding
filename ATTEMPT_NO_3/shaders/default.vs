#version 460 core

layout(location=0) in vec3 pos;

uniform mat4 m;
uniform mat4 v;
uniform mat4 p;

void main()
{
    gl_Position = p * v * m * vec4(pos, 1.0);
}

