#version 460 core

layout (location = 0) in vec3 aPos;   // vertex attribute.
layout (location = 1) in vec3 aColor; // -=-

out vec3 out_color;

uniform mat4 translation;
uniform mat4 view;
uniform mat4 projection;


//  gl_VertexID;

void main()
{
  gl_Position =  projection * view * translation * vec4(aPos.x, aPos.y, aPos.z, 1.0f);
  out_color = aColor;
}

