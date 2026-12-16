#version 460 core

layout(location=0) in vec3 pos;
layout(location=1) in vec3 norm;
layout(location=2) in vec2 uv;

out vec3 pass_norm;
out vec2 pass_uv;
// flat out int pass_block_id;

uniform mat4 m;
uniform mat4 v;
uniform mat4 p;

void main()
{
    gl_Position = p * v * m * vec4(pos, 1.0);

    pass_norm = norm;
    pass_uv = uv;
}


