#version 460 core

layout (location = 0) in vec3 aPos;   // vertex attribute.
layout (location = 1) in vec3 aColor; // -=-
layout (location = 2) in vec2 aTexCoord;

out vec3 out_color;
out vec2 tex_coord;

uniform vec3 our_color;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform float MY_TEST;

void main()
{ // projection * view * model * 
  gl_Position = vec4(aPos.x, aPos.y, aPos.z, MY_TEST);
  out_color = our_color * aColor;
  tex_coord = aTexCoord;
}